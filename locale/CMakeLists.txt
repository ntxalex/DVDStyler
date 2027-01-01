# 1. Discover the native Gettext tools (msgfmt, xgettext, msgmerge)
find_package(Gettext REQUIRED)
include(GNUInstallDirs)

# 2. Automatically discover all existing .po files in this directory
# Replaces the hardcoded LINGUAS list entirely!
file(GLOB PO_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.po")

set(ALL_MO_FILES "")

foreach(PO_FILE ${PO_FILES})
    # Extract the language code (e.g., 'de' from 'D:/.../locale/de.po')
    get_filename_component(LANG_NAME "${PO_FILE}" NAME_WE)

    # Define target path for the generated binary catalog file
    set(MO_OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/${LANG_NAME}/dvdstyler.mo")

    # Replicate the directory creation and compile step
    # Replaces: %/$(PROGNAME).mo: %.po
    add_custom_command(
            OUTPUT "${MO_OUTPUT}"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/${LANG_NAME}"
            COMMAND ${GETTEXT_MSGFMT_EXECUTABLE} -v -o "${MO_OUTPUT}" "${PO_FILE}"
            DEPENDS "${PO_FILE}"
            COMMENT "Compiling translation catalog for language: ${LANG_NAME}"
    )

    list(APPEND ALL_MO_FILES "${MO_OUTPUT}")

    # 3. Define the precise installation path structure for each platform
    if(APPLE)
        # For macOS, install directly into the App Bundle's Contents/locale/ folder
        # Replaces the old Makefile structure: DVDStyler.app/Contents/locale/de/
        install(FILES "${MO_OUTPUT}"
                DESTINATION "dvdstyler.app/Contents/locale/${LANG_NAME}"
                COMPONENT Runtime
        )
    else()
        # Standard installation path for Linux, Windows, and other Unix-like systems
        install(FILES "${MO_OUTPUT}"
                DESTINATION "${CMAKE_INSTALL_LOCALEDIR}/${LANG_NAME}/LC_MESSAGES"
        )
    endif()
endforeach()

# 4. Bind the compiled message catalogs to the global execution tree
add_custom_target(dvdstyler_locales ALL DEPENDS ${ALL_MO_FILES})


# =====================================================================
# Advanced Developer Section: Update POT Template File
# Replaces: make pot => cmake --build . --target dvdstyler_pot
# =====================================================================
if(GETTEXT_XGETTEXT_EXECUTABLE)
    set(POT_OUTPUT "${CMAKE_CURRENT_SOURCE_DIR}/dvdstyler.pot")

    # Collect all project source files to be scanned for strings
    file(GLOB_RECURSE CPP_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/../src/*.cpp")
    file(GLOB_RECURSE BUTTON_XML "${CMAKE_CURRENT_SOURCE_DIR}/../buttons/*.xml")
    file(GLOB_RECURSE OBJECT_XML "${CMAKE_CURRENT_SOURCE_DIR}/../objects/*.xml")
    file(GLOB_RECURSE TRANS_XML  "${CMAKE_CURRENT_SOURCE_DIR}/../transitions/*.xml")

    add_custom_target(dvdstyler_pot
            COMMAND ${GETTEXT_XGETTEXT_EXECUTABLE} -C -k_ -kwxTRANSLATE "-kwxPLURAL:1,2" -o "${POT_OUTPUT}" ${CPP_SOURCES}
            COMMAND ${GETTEXT_XGETTEXT_EXECUTABLE} -j --language=Glade -o "${POT_OUTPUT}" ${BUTTON_XML}
            COMMAND ${GETTEXT_XGETTEXT_EXECUTABLE} -j --language=Glade -o "${POT_OUTPUT}" ${OBJECT_XML}
            COMMAND ${GETTEXT_XGETTEXT_EXECUTABLE} -j --language=Glade -o "${POT_OUTPUT}" "${CMAKE_CURRENT_SOURCE_DIR}/../templates/category.xml"
            COMMAND ${GETTEXT_XGETTEXT_EXECUTABLE} -j --language=Glade -o "${POT_OUTPUT}" ${TRANS_XML}
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            COMMENT "Extracting translation definitions and updating template: dvdstyler.pot"
    )
endif()
