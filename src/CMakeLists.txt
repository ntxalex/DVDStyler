cmake_minimum_required(VERSION 3.16)
project(dvdstyler_bin LANGUAGES CXX)
if(APPLE)
    enable_language(OBJCXX)
endif()

# Find external system packages
find_package(PkgConfig REQUIRED)
find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)
find_package(JPEG REQUIRED)
pkg_check_modules(AVFORMAT REQUIRED IMPORTED_TARGET libavformat)
pkg_check_modules(AVCODEC REQUIRED IMPORTED_TARGET libavcodec)
pkg_check_modules(AVUTIL REQUIRED IMPORTED_TARGET libavutil)
pkg_check_modules(SWSCALE REQUIRED IMPORTED_TARGET libswscale)
pkg_check_modules(FONTCONFIG REQUIRED IMPORTED_TARGET fontconfig)

# Create Version.h
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/Version.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/Version.h"
)

# Define the core source files
set(DVDSTYLER_SOURCES
    Config.cpp Languages.cpp Utils.cpp SysUtils.cpp Cache.cpp
    mediaenc.cpp mediaenc_ffmpeg.cpp mediatrc_ffmpeg.cpp mediactrl_ffmpeg.cpp Palette3D.cpp
    DVDAction.cpp TextSub.cpp Stream.cpp Cell.cpp Vob.cpp Pgc.cpp SubStream.cpp Titleset.cpp DVD.cpp
    MenuObject.cpp MenuPalettes.cpp Menu.cpp Slideshow.cpp MPEG.cpp About.cpp AnimationDlg.cpp
    MessageDlg.cpp SettingsDlg.cpp NewProjectDlg.cpp WelcomeDlg.cpp DVDPropDlg.cpp TemplateDlg.cpp
    VideoFrameDlg.cpp MenuActionsDlg.cpp MenuCellsDlg.cpp MenuPropDlg.cpp MenuObjectPropDlg.cpp MenuEditor.cpp
    VobListBox.cpp AudioPropDlg.cpp VideoPropDlg.cpp SubtitlePropDlg.cpp ChaptersDlg.cpp SlideDlg.cpp TitlePropDlg.cpp
    TitlesetManager.cpp BurnDlg.cpp ProgressDlg.cpp MenuObjectDef.cpp ButtonEditDlg.cpp ButtonAddParamDlg.cpp
    DirCtrl.cpp StatusBar.cpp MainWin.cpp dvdstyler.cpp
    Process.cpp ProcessTranscode.cpp ProcessCleanTemp.cpp ProcessProjectInfo.cpp ProcessMenu.cpp ProcessEncode.cpp
    ProcessMenuTransitions.cpp ProcessSlideshow.cpp ProcessSubtitles.cpp ProcessDvdFilesystem.cpp ProcessPreview.cpp
    ProcessIsoImage.cpp ProcessEccData.cpp ProcessFormatDvd.cpp ProcessBurn.cpp
)

# Add platform specific source files
if(WIN32)
    list(APPEND DVDSTYLER_SOURCES rc/DVDStyler.rc)
    set(GUI_TYPE WIN32)
else()
    set(GUI_TYPE "")
endif()
if(APPLE)
    list(APPEND DVDSTYLER_SOURCES BurnDlgOSX.mm)
endif()

# Generate dvdvml.c (Lex) and dvdvmy.c/.h (Yacc)
BISON_TARGET(MyParser dvdvmy.y ${CMAKE_CURRENT_BINARY_DIR}/dvdvmy.c
    COMPILE_FLAGS "-d -p dvdvm")
FLEX_TARGET(MyLexer dvdvml.l ${CMAKE_CURRENT_BINARY_DIR}/dvdvml.c
    COMPILE_FLAGS "-s -B -Cem -Pdvdvm")
set_source_files_properties(
    ${CMAKE_CURRENT_BINARY_DIR}/dvdvmy.c
    ${CMAKE_CURRENT_BINARY_DIR}/dvdvml.c
    PROPERTIES LANGUAGE CXX COMPILE_FLAGS "-I${CMAKE_CURRENT_SOURCE_DIR}")
add_flex_bison_dependency(MyLexer MyParser)
list(APPEND DVDSTYLER_SOURCES
    ${BISON_MyParser_OUTPUTS} 
    ${FLEX_MyLexer_OUTPUTS}
)

# Create the main executable target
add_executable(dvdstyler ${GUI_TYPE} ${DVDSTYLER_SOURCES})

# Configure include directories
# Includes the parent directory (-I..) and the binary directory where dvdvmy.h is generated
target_include_directories(dvdstyler PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_BINARY_DIR}
)
if(WIN32)
    target_include_directories(dvdstyler BEFORE PRIVATE
            $<$<COMPILE_LANGUAGE:RC>:${wxWidgets_INCLUDE_DIRS}>
            $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_BINARY_DIR}>)
endif()

# Link required target libraries
target_link_libraries(dvdstyler PRIVATE
    wxvilla
    JPEG::JPEG
    PkgConfig::AVFORMAT
    PkgConfig::AVCODEC
    PkgConfig::AVUTIL
    PkgConfig::SWSCALE
    PkgConfig::FONTCONFIG
)

# Process the 'rc' subdirectory
add_subdirectory(rc)

# Search for ffmpeg
find_program(FFMPEG_EXE ffmpeg)
if(NOT FFMPEG_EXE)
    message(FATAL_ERROR "\nDVDStyler requires ffmpeg tools.\nPlease check that ffmpeg is in your system PATH."
    )
endif()
message(STATUS "Found FFmpeg executable: ${FFMPEG_EXE}")

# Search for dvdauthor
find_program(DVDAUTHOR_EXE dvdauthor)
if(NOT DVDAUTHOR_EXE)
    message(FATAL_ERROR "\nDVDStyler requires dvdauthor >= 0.7.0.\nPlease check that dvdauthor is in your system PATH.")
endif()
message(STATUS "Found dvdauthor executable: ${DVDAUTHOR_EXE}")

# Search for mkisofs
find_program(MKISOFS_EXE mkisofs)
if(NOT MKISOFS_EXE)
    message(FATAL_ERROR "\nDVDStyler requires mkisofs (cdrtools).\nPlease check that mkisofs is in your system PATH.")
endif()
message(STATUS "Found mkisofs executable: ${MKISOFS_EXE}")

# Platform-specific check
if(APPLE)
    # Link the native macOS DiscRecording framework for DVD burning
    target_link_libraries(dvdstyler PRIVATE "-framework DiscRecording")
    message(STATUS "macOS detected: Linked DiscRecording framework.")
else()
    find_program(GROWISOFS_EXE growisofs)
    if(NOT GROWISOFS_EXE)
        message(FATAL_ERROR "\nDVDStyler requires growisofs (dvd+rw-tools).\nPlease check that growisofs is in your system PATH.")
    endif()
    message(STATUS "Found growisofs executable: ${GROWISOFS_EXE}")
endif()

# Copy ffmpeg VBR plugin and local resources to build directory
if(WIN32)
    file(GLOB VBR_TXT_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.txt")
    set(VBR_FILES
            "${CMAKE_CURRENT_SOURCE_DIR}/ffmpeg-vbr.bat"
            "${CMAKE_CURRENT_SOURCE_DIR}/ff_vbr.ini"
            "${CMAKE_CURRENT_SOURCE_DIR}/ff_vbr.pdf"
            ${VBR_TXT_FILES}
    )
    add_custom_command(TARGET dvdstyler POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${VBR_FILES}
            "$<TARGET_FILE_DIR:dvdstyler>/"
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/German"
            "$<TARGET_FILE_DIR:dvdstyler>/German"
            COMMENT "Copying ffmpeg-vbr plugin and local resources to build directory..."
    )
endif()
