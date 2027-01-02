#!/usr/bin/env bash
# Headless smoke test for the macOS DMG: mount it read-only, copy the app out,
# and use the bundled tools to generate DVDs with default and mplex settings.
set -euo pipefail

DMG=${1:?Usage: test-macos-dmg.sh <dmg>}
WORK_DIR=${WORK_DIR:-${RUNNER_TEMP:-${TMPDIR:-/tmp}}/dvdstyler-dmg-test}
TIMEOUT_SEC=${TIMEOUT_SEC:-900}

fail() { echo "ERROR: $*" >&2; exit 1; }
[ -f "$DMG" ] || fail "DMG does not exist: $DMG"
case "$WORK_DIR" in
  ""|/|"$HOME") fail "Refusing unsafe WORK_DIR: $WORK_DIR" ;;
esac

MOUNT=$WORK_DIR/mount
APP=$WORK_DIR/app/DVDStyler.app
BIN_DIR=$APP/Contents/MacOS
MOUNTED=0
cleanup() {
  if [ "$MOUNTED" -eq 1 ]; then
    hdiutil detach "$MOUNT" -quiet || true
  fi
}
trap cleanup EXIT

rm -rf "$WORK_DIR"
mkdir -p "$MOUNT" "$WORK_DIR/app" "$WORK_DIR/tests"
hdiutil attach -quiet -nobrowse -readonly -mountpoint "$MOUNT" "$DMG"
MOUNTED=1
[ -d "$MOUNT/DVDStyler.app" ] || fail "DMG does not contain DVDStyler.app."
ditto "$MOUNT/DVDStyler.app" "$APP"
hdiutil detach "$MOUNT" -quiet
MOUNTED=0

[ -x "$BIN_DIR/DVDStyler" ] || fail "Missing bundled DVDStyler executable."
[ -x "$BIN_DIR/ffmpeg" ] || fail "Missing bundled ffmpeg executable."
[ -x "$BIN_DIR/mplex" ] || fail "Missing bundled mplex executable."

# Do not let Homebrew, MacPorts or the checkout satisfy a missing dependency.
export PATH="$BIN_DIR:/usr/bin:/bin:/usr/sbin:/sbin"
echo "PATH=$PATH"

MEDIA=$WORK_DIR/media
mkdir -p "$MEDIA"
run_ffmpeg() {
  if ! "$BIN_DIR/ffmpeg" -hide_banner -loglevel error "$@" >> "$WORK_DIR/ffmpeg.log" 2>&1; then
    cat "$WORK_DIR/ffmpeg.log" >&2
    fail "Bundled ffmpeg failed: $*"
  fi
}

echo "=== Generate test media with bundled ffmpeg ==="
run_ffmpeg -f lavfi -i testsrc=size=720x576:rate=25 -frames:v 1 -y "$MEDIA/bg.jpg"
run_ffmpeg -f lavfi -i testsrc=size=720x576:rate=25 -f lavfi -i sine=frequency=440:sample_rate=48000 \
  -t 5 -target pal-dvd -y "$MEDIA/test.mpg"
run_ffmpeg -f lavfi -i sine=frequency=660:sample_rate=48000 -t 3 -c:a mp2 -b:a 192k -y "$MEDIA/menu.mp2"

test_generate() {
  local name=$1 use_mplex=$2 t home config audio_xml log pid elapsed timed_out exit_code
  t=$WORK_DIR/tests/$name
  home=$t/home
  config="$home/Library/Preferences/DVDStyler Preferences"
  audio_xml=
  if [ "$use_mplex" -eq 1 ]; then
    audio_xml="<audio>$MEDIA/menu.mp2</audio>"
  fi

  echo
  echo "===== $name ====="
  mkdir -p "$t/out" "$t/tmp" "$(dirname "$config")"
  cat > "$config" <<CONFIG
[Interface]
LanguageCode=en
CacheClearPrompt=1
CONFIG

  if [ "$use_mplex" -eq 1 ]; then
    cat >> "$config" <<CONFIG

[Generate]
UseMplex=1
UseMplexForMenus=1
CONFIG
  fi
  # Older wxWidgets versions use the bare application name on macOS.
  cp "$config" "$home/Library/Preferences/DVDStyler"

  cat > "$t/test.dvds" <<PROJECT
<?xml version="1.0" encoding="utf-8"?>
<dvdstyler format="4" name="TEST" videoFormat="2" audioFormat="3" aspectRatio="1">
  <vmgm><menus><video format="pal"/><pgc entry="title"><vob pause="inf">$audio_xml<menu videoFormat="PAL" aspectRatio="1">
    <svg width="720" height="576"><rect width="720" height="576" id="backgroundColour" fill="#2040a0"/>
    <image width="720" height="576" id="background" xlink:href="$MEDIA/bg.jpg"/></svg>
  </menu></vob></pgc></menus></vmgm>
  <titleset><titles><video format="pal"/><pgc><vob file="$MEDIA/test.mpg"/></pgc></titles></titleset>
</dvdstyler>
PROJECT

  log=$t/dvdstyler.log
  (
    cd "$BIN_DIR"
    exec env -i HOME="$home" PATH="$PATH" TMPDIR="$t/tmp" LANG=en_US.UTF-8 \
      ./DVDStyler -s -e -t "$t/tmp" -o "$t/out" "$t/test.dvds"
  ) > "$log" 2>&1 &
  pid=$!
  elapsed=0
  timed_out=0
  while kill -0 "$pid" 2>/dev/null; do
    if [ "$elapsed" -ge "$TIMEOUT_SEC" ]; then
      echo "ERROR: $name : DVDStyler did not exit within $TIMEOUT_SEC s" | tee -a "$log" >&2
      timed_out=1
      kill -TERM "$pid" 2>/dev/null || true
      sleep 5
      kill -KILL "$pid" 2>/dev/null || true
      break
    fi
    sleep 1
    elapsed=$((elapsed + 1))
  done
  if wait "$pid"; then exit_code=0; else exit_code=$?; fi

  echo "---- DVDStyler log ($name) ----"
  cat "$log"
  echo "---- end ----"

  local vts=$t/out/VIDEO_TS
  local ifo=0
  local -a vobs=()
  [ -f "$vts/VIDEO_TS.IFO" ] && ifo=1
  shopt -s nullglob
  vobs=("$vts"/*.VOB)
  shopt -u nullglob
  echo "Output files ($name):"
  find "$t/out" -type f -print

  local ok=1
  if [ "$timed_out" -eq 1 ] || [ "$exit_code" -ne 0 ] || [ "$ifo" -ne 1 ] || [ "${#vobs[@]}" -eq 0 ]; then
    ok=0
  fi
  if [ "$use_mplex" -eq 1 ]; then
    local ran_mplex=0 mplex_failed=0
    grep -Eq 'Executing command: .*mplex' "$log" && ran_mplex=1 || true
    grep -Eq "Execution of command '[^']*mplex" "$log" && mplex_failed=1 || true
    echo "mplex ran: $ran_mplex, mplex failed: $mplex_failed"
    if [ "$ran_mplex" -ne 1 ] || [ "$mplex_failed" -ne 0 ]; then ok=0; fi
  fi

  if [ "$ok" -eq 1 ]; then
    echo "PASS ($name): VIDEO_TS.IFO and ${#vobs[@]} VOB file(s) generated"
    return 0
  fi
  echo "ERROR: FAIL ($name): exit=$exit_code timed_out=$timed_out VIDEO_TS.IFO=$ifo VOBs=${#vobs[@]}" >&2
  return 1
}

results=0
test_generate default 0 || results=1
test_generate mplex 1 || results=1
echo "results: $([ "$results" -eq 0 ] && echo PASS || echo FAIL)"
[ "$results" -eq 0 ] || exit 1
echo "ALL PASS"