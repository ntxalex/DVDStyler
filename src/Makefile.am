bin_PROGRAMS = dvdstyler
dvdstyler_SOURCES = Config.cpp Languages.cpp Utils.cpp SysUtils.cpp Cache.cpp\
 mediaenc.cpp mediaenc_ffmpeg.cpp mediatrc_ffmpeg.cpp mediactrl_ffmpeg.cpp Palette3D.cpp\
 DVDAction.cpp TextSub.cpp Stream.cpp Cell.cpp Vob.cpp Pgc.cpp SubStream.cpp Titleset.cpp DVD.cpp dvdvml.cpp dvdvmy.cpp\
 MenuObject.cpp MenuPalettes.cpp Menu.cpp Slideshow.cpp MPEG.cpp About.cpp AnimationDlg.cpp\
 MessageDlg.cpp SettingsDlg.cpp NewProjectDlg.cpp WelcomeDlg.cpp DVDPropDlg.cpp TemplateDlg.cpp\
 VideoFrameDlg.cpp MenuActionsDlg.cpp MenuCellsDlg.cpp MenuPropDlg.cpp MenuObjectPropDlg.cpp MenuEditor.cpp\
 VobListBox.cpp AudioPropDlg.cpp VideoPropDlg.cpp SubtitlePropDlg.cpp ChaptersDlg.cpp SlideDlg.cpp TitlePropDlg.cpp\
 TitlesetManager.cpp BurnDlg.cpp ProgressDlg.cpp MenuObjectDef.cpp ButtonEditDlg.cpp ButtonAddParamDlg.cpp\
 DirCtrl.cpp StatusBar.cpp MainWin.cpp dvdstyler.cpp\
 Process.cpp ProcessTranscode.cpp ProcessCleanTemp.cpp ProcessProjectInfo.cpp ProcessMenu.cpp ProcessEncode.cpp\
 ProcessMenuTransitions.cpp ProcessSlideshow.cpp ProcessSubtitles.cpp ProcessDvdFilesystem.cpp ProcessPreview.cpp\
 ProcessIsoImage.cpp ProcessEccData.cpp ProcessFormatDvd.cpp ProcessBurn.cpp 

if OSX
dvdstyler_SOURCES += BurnDlgOSX.mm
endif

# -iquote, not -I: on case-insensitive file systems (Windows) -I. would make
# system headers' #include <process.h> pick up our Process.h.
DEFAULT_INCLUDES = -iquote . -iquote $(srcdir)
AM_CXXFLAGS = @CXXFLAGS@ -I..
if WINDOWS
# Windows resources (icon, cursors, version info, wx manifest), compiled with
# the windres command line from `wx-config --rescomp`. The .rc file uses paths
# relative to the top source dir.
WIN_RES = dvdstyler_res.o
# GUI subsystem: no console window when DVDStyler.exe is started
AM_LDFLAGS = -mwindows
endif
LDADD = ../wxVillaLib/libwxvilla.a -ljpeg $(WIN_RES)
EXTRA_dvdstyler_DEPENDENCIES = $(WIN_RES)
CLEANFILES = $(WIN_RES)

dvdstyler_res.o: rc/DVDStyler.rc Version.h
	cd $(top_srcdir) && $(WX_RESCOMP) -I$(abs_top_builddir)/src -i src/rc/DVDStyler.rc -o $(abs_builddir)/dvdstyler_res.o

EXTRA_DIST = dvdvml.l dvdvmy.y
MAINTAINERCLEANFILES = dvdvml.cpp dvdvmy.cpp dvdvmy.h

dvdvml.cpp: dvdvml.l
	$(FLEX) -s -B -Cem -o$@ -Pdvdvm $<

dvdvmy.cpp dvdvmy.h: dvdvmy.y
	$(BISON) --defines=dvdvmy.h -o dvdvmy.cpp -d -p dvdvm $<

dvdvml.o: dvdvmy.h

SUBDIRS = rc

run: $(bin_PROGRAMS)
	./$(bin_PROGRAMS)
