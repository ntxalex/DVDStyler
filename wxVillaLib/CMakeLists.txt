cmake_minimum_required(VERSION 3.16)
project(wxVillaLib LANGUAGES CXX)

# Find external system packages
find_package(PkgConfig REQUIRED)
find_package(wxWidgets REQUIRED COMPONENTS html,core,net,adv,media)
include(${wxWidgets_USE_FILE})
pkg_check_modules(LIBEXIF REQUIRED IMPORTED_TARGET libexif)
pkg_check_modules(WXSVG REQUIRED IMPORTED_TARGET libwxsvg)

# Search GNOMEUI2 only on Linux systems
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    pkg_check_modules(GNOMEUI2 REQUIRED IMPORTED_TARGET libgnomeui-2.0)
endif()

# Define the static library
add_library(wxvilla STATIC
    ImageProc.cpp
    imagjpg.cpp
    PipeExecute.cpp
    PropDlg.cpp
    SConv.cpp
    SingleThumbnailDlg.cpp
    Thumbnails.cpp
    ThumbnailFactory.cpp
    ProgramProcess.cpp
    utils.cpp
    VerticalToolbar.cpp
)

# Set compiler flags (-DWX_SVG)
target_compile_definitions(wxvilla PRIVATE WX_SVG)

# 6. Link dependencies to the library
target_link_libraries(wxvilla
    PRIVATE PkgConfig::LIBEXIF
    PUBLIC PkgConfig::WXSVG
    PUBLIC ${wxWidgets_LIBRARIES}
)

# Link GNOMEUI2 additionally if running on Linux
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_libraries(wxvilla PRIVATE PkgConfig::GNOMEUI2)
endif()

# Expose header paths of this library to the main project (src)
target_include_directories(wxvilla
    PUBLIC ${wxWidgets_INCLUDE_DIRS}
)
