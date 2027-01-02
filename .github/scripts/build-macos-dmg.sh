#!/usr/bin/env bash
# Build a self-contained Apple Silicon macOS DMG using Homebrew dependencies.
set -euo pipefail

SRC_DIR=$PWD
VERSION=$(sed -n 's/^AC_INIT(\[DVDStyler\],\[\([^]]*\)\].*/\1/p' configure.ac)
[ -n "$VERSION" ] || { echo "cannot read version from configure.ac" >&2; exit 1; }
NAME=DVDStyler-$VERSION-macOS-arm64
WXSVG_VERSION=${WXSVG_VERSION:-1.5.25}
BREW_PREFIX=$(brew --prefix)
FFMPEG_PREFIX=$(brew --prefix ffmpeg-full)
WX_CONFIG=$BREW_PREFIX/bin/wx-config
OUT_DIR=${OUT_DIR:-$SRC_DIR/dist}
JOBS=${JOBS:-$(sysctl -n hw.ncpu)}
WORK=$(mktemp -d "${TMPDIR:-/tmp}/dvdstyler-macos.XXXXXX")
WORK=$(cd "$WORK" && pwd -P)
DEPS=$WORK/deps
MOUNT=$WORK/mount
MOUNTED=0

cleanup() {
  if [ "$MOUNTED" -eq 1 ]; then
    hdiutil detach "$MOUNT" -quiet || true
  fi
  rm -rf "$WORK"
}
trap cleanup EXIT
fail() { echo "ERROR: $*" >&2; exit 1; }

[ "$(uname -m)" = arm64 ] || fail "This build must run on Apple Silicon (arm64)."
[ -x "$FFMPEG_PREFIX/bin/ffmpeg" ] || fail "ffmpeg-full is not installed."
[ -x "$WX_CONFIG" ] || fail "Homebrew wxWidgets is not installed."

# The existing app-bundle make targets expect Homebrew at /opt/local.
if [ ! -e /opt/local ] && [ ! -L /opt/local ]; then
  sudo ln -s "$BREW_PREFIX" /opt/local
fi
[ -d /opt/local ] || fail "/opt/local must resolve to the Homebrew prefix."
[ "$(cd /opt/local && pwd -P)" = "$(cd "$BREW_PREFIX" && pwd -P)" ] \
  || fail "/opt/local does not point to the active Homebrew prefix."

export PATH="$(brew --prefix gettext)/bin:$(brew --prefix bison)/bin:$(brew --prefix flex)/bin:$FFMPEG_PREFIX/bin:$BREW_PREFIX/bin:$PATH"
export PKG_CONFIG_PATH="$DEPS/lib/pkgconfig:$FFMPEG_PREFIX/lib/pkgconfig:$BREW_PREFIX/lib/pkgconfig${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"
export CPPFLAGS="-I$DEPS/include -I$FFMPEG_PREFIX/include -I$BREW_PREFIX/include${CPPFLAGS:+ $CPPFLAGS}"
export LDFLAGS="-L$DEPS/lib -L$FFMPEG_PREFIX/lib -L$BREW_PREFIX/lib${LDFLAGS:+ $LDFLAGS}"

mkdir -p "$WORK/wxsvg" "$WORK/build" "$WORK/stage" "$MOUNT" "$OUT_DIR"

echo "=== Build wxSVG $WXSVG_VERSION against Homebrew wxWidgets and ffmpeg-full ==="
curl -fsSL --retry 3 \
  "https://downloads.sourceforge.net/wxsvg/wxsvg-$WXSVG_VERSION.tar.bz2" \
  -o "$WORK/wxsvg.tar.bz2"
tar -xjf "$WORK/wxsvg.tar.bz2" -C "$WORK/wxsvg" --strip-components=1
(
  cd "$WORK/wxsvg"
  autoreconf -fi
  ./configure --prefix="$DEPS" --with-wx-config="$WX_CONFIG" --enable-shared --disable-static
  make -j"$JOBS"
  make install
)

echo "=== Configure and build DVDStyler $VERSION ==="
tar -C "$SRC_DIR" --exclude=.git --exclude=dist -cf - . | tar -C "$WORK/build" -xf -
BUILD_DIR=$WORK/build
(
  cd "$BUILD_DIR"
  ./autogen.sh
  ./configure --prefix=/usr/local --with-wx-config="$WX_CONFIG"
  make -j"$JOBS"
  make FFMPEG_BIN="$FFMPEG_PREFIX/bin/ffmpeg" DVDStyler.app
  make FFMPEG_BIN="$FFMPEG_PREFIX/bin/ffmpeg" \
    FFMPEG_LIB_DIRS="-s $FFMPEG_PREFIX/lib -s $DEPS/lib" libs
)

APP=$BUILD_DIR/DVDStyler.app
BIN_DIR=$APP/Contents/MacOS
LIB_DIR=$APP/Contents/libs
BINARIES=(DVDStyler spumux dvdauthor mplex mkisofs ffmpeg)
[ -d "$APP/Contents" ] || fail "DVDStyler.app was not created."

# Do not ship Homebrew's fonts.conf, which references /opt/homebrew paths.
cat > "$APP/Contents/Resources/fonts.conf" <<'FONTCONFIG'
<?xml version="1.0"?>
<fontconfig>
  <dir>/System/Library/Fonts</dir>
  <dir>/System/Library/Fonts/Supplemental</dir>
  <dir>/Library/Fonts</dir>
  <dir>~/Library/Fonts</dir>
  <cachedir prefix="xdg">fontconfig</cachedir>
</fontconfig>
FONTCONFIG

plutil -lint "$APP/Contents/Info.plist"
[ -d "$LIB_DIR" ] || fail "The app bundle has no Contents/libs directory."
for tool in "${BINARIES[@]}"; do
  [ -x "$BIN_DIR/$tool" ] || fail "Missing bundled executable: $tool"
done

shopt -s nullglob
LIBRARIES=("$LIB_DIR"/*.dylib)
[ "${#LIBRARIES[@]}" -gt 0 ] || fail "No shared libraries were bundled."

# Inspect load commands rather than dylib IDs, which are not dependencies.
verify_libraries() {
  local binary=$1 dependencies dependency resolved parent
  dependencies=$(otool -l "$binary" | awk '
    $1 == "cmd" { load = ($2 ~ /^LC_(LOAD|LOAD_WEAK|REEXPORT|LOAD_UPWARD)_DYLIB$/) }
    load && $1 == "name" { print $2; load = 0 }
  ')
  while IFS= read -r dependency; do
    [ -n "$dependency" ] || continue
    case "$dependency" in
      /System/Library/*|/usr/lib/*) continue ;;
      @executable_path/*) resolved="$BIN_DIR/${dependency#@executable_path/}" ;;
      @loader_path/*) resolved="$(dirname "$binary")/${dependency#@loader_path/}" ;;
      *) fail "Non-system dependency is not bundled: $dependency ($binary)" ;;
    esac
    [ -f "$resolved" ] || fail "Missing bundled dependency: $dependency ($binary)"
    [ ! -L "$resolved" ] || fail "Bundled dependency is a symlink: $dependency ($binary)"
    parent=$(cd "$(dirname "$resolved")" && pwd -P)
    case "$parent/$(basename "$resolved")" in
      "$APP"/*) ;;
      *) fail "Dependency resolves outside the app bundle: $dependency ($binary)" ;;
    esac
  done <<< "$dependencies"
}

echo "=== Verify bundled binaries and library resolution ==="
for binary in "$BIN_DIR"/DVDStyler "$BIN_DIR"/spumux "$BIN_DIR"/dvdauthor \
  "$BIN_DIR"/mplex "$BIN_DIR"/mkisofs "$BIN_DIR"/ffmpeg "${LIBRARIES[@]}"; do
  architectures=$(lipo -archs "$binary")
  [[ " $architectures " == *" arm64 "* ]] || fail "$binary is not arm64: $architectures"
  verify_libraries "$binary"
done
env -i HOME="$HOME" PATH=/usr/bin:/bin "$BIN_DIR/ffmpeg" -version >/dev/null

echo "=== Create and inspect compressed DMG ==="
cp -R "$APP" "$WORK/stage/DVDStyler.app"
cp "$BUILD_DIR/ChangeLog" "$WORK/stage/ChangeLog"
cp "$BUILD_DIR/installer/Important notes.rtf" "$WORK/stage/Important notes.rtf"
ln -s /Applications "$WORK/stage/Applications"
DMG=$OUT_DIR/$NAME.dmg
rm -f "$DMG" "$DMG.sha256"
hdiutil create -quiet -volname DVDStyler -srcfolder "$WORK/stage" \
  -format UDZO -imagekey zlib-level=9 "$DMG"
hdiutil attach -quiet -nobrowse -readonly -mountpoint "$MOUNT" "$DMG"
MOUNTED=1
[ -d "$MOUNT/DVDStyler.app" ] || fail "DMG does not contain DVDStyler.app."
[ -f "$MOUNT/ChangeLog" ] || fail "DMG does not contain ChangeLog."
[ -f "$MOUNT/Important notes.rtf" ] || fail "DMG does not contain Important notes.rtf."
[ -L "$MOUNT/Applications" ] || fail "DMG does not contain the Applications shortcut."
for tool in "${BINARIES[@]}"; do
  [ -x "$MOUNT/DVDStyler.app/Contents/MacOS/$tool" ] \
    || fail "DMG is missing bundled executable: $tool"
done
hdiutil detach "$MOUNT" -quiet
MOUNTED=0

(cd "$OUT_DIR" && shasum -a 256 "$NAME.dmg" > "$NAME.dmg.sha256" && shasum -a 256 -c "$NAME.dmg.sha256")
ls -lh "$DMG" "$DMG.sha256"