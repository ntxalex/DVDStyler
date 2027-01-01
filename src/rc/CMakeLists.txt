cmake_minimum_required(VERSION 3.16)
project(DVDStylerRC)

# Collect all .png and .cur resource files from the directory
file(GLOB RC_RESOURCES "*.png" "*.cur")

# Install the resource files (defaults to 'share', e.g. /usr/local/share/dvdstyler/rc)
include(GNUInstallDirs)
set(PKG_DATA_DIR "${CMAKE_INSTALL_FULL_DATADIR}/dvdstyler/rc")
install(FILES ${RC_RESOURCES} DESTINATION "${PKG_DATA_DIR}")

# Expose the resource files as a target for IDEs like CLion
# This ensures that CLion displays the files nicely in the project tree view
add_custom_target(rc_files SOURCES ${RC_RESOURCES})
