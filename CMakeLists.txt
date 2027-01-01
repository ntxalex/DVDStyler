cmake_minimum_required(VERSION 3.16)
project(DVDStyler LANGUAGES CXX)
set(VERSION "3.3b7")
set(CPACK_PACKAGE_VERSION "${VERSION}")

# Enable Objective-C++ only if compiling on macOS
if(APPLE)
    enable_language(OBJCXX)
endif()

# Global C++ standard configuration
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include standard GNU installation directories (e.g., share, bin, doc)
include(GNUInstallDirs)

# Add subdirectories (equivalent to SUBDIRS)
add_subdirectory(wxVillaLib)
add_subdirectory(src)
add_subdirectory(docs)
add_subdirectory(locale)

# Define the package data directory (matches the old @datadir@/@PACKAGE@)
set(DVDSTYLER_DATADIR "${CMAKE_INSTALL_DATADIR}/dvdstyler")
if (!win32)
    target_compile_definitions(dvdstyler PRIVATE
        DATADIR="${CMAKE_INSTALL_PREFIX}/${DVDSTYLER_DATADIR}"
        LOCALEDIR="${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LOCALEDIR}"
    )
endif ()

# Installation target for the main executable (standard "bin" folder)
install(TARGETS dvdstyler RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# Install documentation files
set(DOC_FILES AUTHORS COPYING INSTALL README ChangeLog)
install(FILES ${DOC_FILES} DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/doc/dvdstyler)

# Install the background directory
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/backgrounds/"
    DESTINATION "${DVDSTYLER_DATADIR}/backgrounds"
    FILES_MATCHING
    PATTERN "*.jpg"
    PATTERN "*.png"
)

# Install the entire buttons directory structure
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/buttons/"
        DESTINATION "${DVDSTYLER_DATADIR}/buttons"
        FILES_MATCHING
        PATTERN "*.xml"
        PATTERN "*.lst"
)

# Install the entire objects directory structure
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/objects/"
        DESTINATION "${DVDSTYLER_DATADIR}/objects"
        FILES_MATCHING
        PATTERN "*.xml"
)

# Install the entire templates directory structure
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/templates/"
        DESTINATION "${DVDSTYLER_DATADIR}/templates"
        FILES_MATCHING
        PATTERN "*.dvdt"
        PATTERN "*.png"
)

# Install the transitions directory
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/transitions/"
        DESTINATION "${DVDSTYLER_DATADIR}/transitions"
        FILES_MATCHING
        PATTERN "*.xml"
)

# Install the data directory
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/data/"
        DESTINATION "${DVDSTYLER_DATADIR}/data"
        FILES_MATCHING
        PATTERN "*.mpg"
        PATTERN "*.rgb"
)
install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/data/dvdstyler.desktop"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/applications"
)
install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/data/dvdstyler.png"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/pixmaps"
)
install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/data/dvdstyler.appdata.xml"
        DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/metainfo"
)

add_dependencies(dvdstyler dvdstyler_locales)

# macOS specific application bundle configuration (DVDStyler.app)
# 1. Build the project first: cmake --build build
# 2. Execute BundleUtilities and library fixups: cmake --install build --prefix ./dist
# 3. Build DMG: cd build; cpack
if(APPLE)
    # Generate the actual Info.plist from Info.plist.in by replacing @VERSION@
    configure_file(
            "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
            "${CMAKE_CURRENT_BINARY_DIR}/Info.plist"
            @ONLY
    )

    # Configure the 'dvdstyler' executable target from the src folder as a macOS Bundle
    set_target_properties(dvdstyler PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_BINARY_DIR}/Info.plist"
        OUTPUT_NAME "DVDStyler"
    )

    # Define resource files and directories to be bundled into the application
    set(BUNDLE_RESOURCES
        src/rc/dvdstyler.icns
        backgrounds
        buttons
        objects
        templates
        data
        transitions
        locale
    )
    file(GLOB DOC_ZIPS "${CMAKE_CURRENT_SOURCE_DIR}/docs/*.zip")
    file(GLOB CURSOR_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/rc/*.cur")

    # Attach resources to the executable target
    target_sources(dvdstyler PRIVATE
            ${BUNDLE_RESOURCES}
            ${DOC_ZIPS}
            ${CURSOR_FILES}
            /opt/local/etc/fonts/fonts.conf)

    # Set the destination inside the .app bundle (Contents/Resources/)
    set_source_files_properties(${BUNDLE_RESOURCES} PROPERTIES
        MACOSX_BUNDLE_LOCATION Resources
    )
    set_source_files_properties(${DOC_ZIPS} PROPERTIES MACOSX_BUNDLE_LOCATION docs)
    set_source_files_properties(${CURSOR_FILES} PROPERTIES MACOSX_BUNDLE_LOCATION rc)
    set_source_files_properties(/opt/local/etc/fonts/fonts.conf PROPERTIES MACOSX_BUNDLE_LOCATION Resources)
    set_source_files_properties(backgrounds buttons objects templates data locale transitions PROPERTIES
            MACOSX_BUNDLE_LOCATION "."
    )

    # Post-build commands to create PkgInfo, embed external tools, and strip binaries
    # ---------------------------------------------------------------------------
    # macOS Bundle Post-Build Configuration (Binary Stripping & CLI Embedding)
    # ---------------------------------------------------------------------------

    # Ensure the final compiled binary matches the exact casing inside Info.plist
    set_target_properties(dvdstyler PROPERTIES
            OUTPUT_NAME "DVDStyler"
    )

    add_custom_command(TARGET dvdstyler POST_BUILD
        # Ensure the MacOS target bundle folder exists
        COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:dvdstyler>

        # Create the required low-level PkgInfo file inside Contents/
        COMMAND echo -n "APPL????" > $<TARGET_BUNDLE_CONTENT_DIR:dvdstyler>/PkgInfo

        # Copy external utility tools directly into the bundle's MacOS folder alongside the main binary
        COMMAND ${CMAKE_COMMAND} -E copy
        /opt/local/bin/spumux
        /opt/local/bin/dvdauthor
        /opt/local/bin/mplex
        /opt/local/bin/mkisofs
        /opt/local/bin/ffmpeg
        $<TARGET_FILE_DIR:dvdstyler>/

        # Strip debugging symbols from the main executables to minimize bundle footprint
        COMMAND strip $<TARGET_FILE:dvdstyler>
        COMMAND strip $<TARGET_FILE_DIR:dvdstyler>/spumux
        COMMAND strip $<TARGET_FILE_DIR:dvdstyler>/dvdauthor
        COMMAND strip $<TARGET_FILE_DIR:dvdstyler>/mplex
        COMMAND strip $<TARGET_FILE_DIR:dvdstyler>/mkisofs
        COMMAND strip $<TARGET_FILE_DIR:dvdstyler>/ffmpeg

        COMMENT "Embedding external CLI tools and stripping binaries"
    )

    # ---------------------------------------------------------------------------
    # macOS Bundle Fixup (Resolving and embedding shared library dependencies)
    # ---------------------------------------------------------------------------

    # BundleUtilities operates during the installation phase, so we define an install target
    install(TARGETS dvdstyler BUNDLE DESTINATION .)

    # Generate a custom installation script to resolve dynamic link libraries (.dylib)
    install(CODE "
        # Define the absolute path to the generated app bundle
        set(APPS \"\${CMAKE_INSTALL_PREFIX}/dvdstyler.app\")

        # List all additional binaries embedded inside the bundle that require library resolution
        set(BU_CHROOT_BUNDLE_LIBS
            \"\${APPS}/Contents/MacOS/spumux\"
            \"\${APPS}/Contents/MacOS/dvdauthor\"
            \"\${APPS}/Contents/MacOS/mplex\"
            \"\${APPS}/Contents/MacOS/mkisofs\"
            \"\${APPS}/Contents/MacOS/ffmpeg\"
        )

        # Specify search directories for dependencies (e.g., MacPorts paths)
        set(DIRS \"/opt/local/lib\")

        # Load the standard CMake BundleUtilities module
        include(BundleUtilities)

        # Run fixup_bundle to copy .dylib files into the bundle and update their internal install names
        fixup_bundle(\"\${APPS}\" \"\${BU_CHROOT_BUNDLE_LIBS}\" \"\${DIRS}\")
    " COMPONENT Runtime)

    # ---------------------------------------------------------------------------
    # macOS DMG Packaging Configuration (CPack)
    # ---------------------------------------------------------------------------

    # Define package metadata variables
    set(CPACK_PACKAGE_NAME "DVDStyler")
    set(CPACK_PACKAGE_VENDOR "DVDStyler Project")
    set(CPACK_PACKAGE_VERSION "3.2.1") # Replace with your actual dynamic version if available

    # Choose the DragNDrop generator to automatically create a .dmg file
    set(CPACK_GENERATOR "DragNDrop")

    # Configure the DMG background image and icon layout if desired (optional)
    # set(CPACK_DMG_BACKGROUND_IMAGE "${CMAKE_CURRENT_SOURCE_DIR}/installer/background.png")

    # Define extra files to be included at the root level of the DMG
    # Replaces the manual 'cp ChangeLog' and 'Important notes.rtf' from Makefile.am
    set(CPACK_RESOURCE_FILE_README "${CMAKE_CURRENT_SOURCE_DIR}/ChangeLog")

    # Copy additional documentation files directly to the root of the install directory
    # so they land safely inside the DMG package structure
    install(FILES
            "${CMAKE_CURRENT_SOURCE_DIR}/ChangeLog"
            "${CMAKE_CURRENT_SOURCE_DIR}/installer/Important notes.rtf"
            DESTINATION .
    )

    # CPack automatically creates the /Applications symlink for DragNDrop generator!
    set(CPACK_DMG_VOLUME_NAME "DVDStyler")

    # Initialize the CPack module (Must be included LAST in the CMakeLists.txt)
    include(CPack)
endif()