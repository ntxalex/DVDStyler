find_program(XSLTPROC_BIN xsltproc REQUIRED)

include(GNUInstallDirs)
set(DVDSTYLER_DATADIR "${CMAKE_INSTALL_DATADIR}/dvdstyler")

# Install man page
if(NOT WIN32)
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/dvdstyler.1"
            DESTINATION "${CMAKE_INSTALL_MANDIR}/man1"
    )
endif()

# Build and install help files
file(GLOB XML_GUIDE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/DVDStylerGuide_*.xml")
set(ALL_HELP_ZIPS "")
set(ALL_TEMP_DIRS "")
set(DOCBOOK_URL "http://docbook.sourceforge.net/release/xsl/current/htmlhelp/htmlhelp.xsl")
foreach(XML_FILE ${XML_GUIDE_FILES})
    get_filename_component(FILE_NAME "${XML_FILE}" NAME)

    if(FILE_NAME MATCHES "DVDStylerGuide_(.+)\\.xml")
        set(LANG "${CMAKE_MATCH_1}")

        set(XML_SOURCE "${XML_FILE}")
        set(ZIP_OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/help_${LANG}.zip")
        set(TEMP_DIR "${CMAKE_CURRENT_BINARY_DIR}/temp_${LANG}")

        if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/images/${LANG}")
            set(IMG_DIR "images/${LANG}")
        else()
            set(IMG_DIR "images/en")
        endif()

        file(MAKE_DIRECTORY "${TEMP_DIR}")
        list(APPEND ALL_TEMP_DIRS "${TEMP_DIR}")

        add_custom_command(
                OUTPUT "${ZIP_OUTPUT}"
                COMMAND ${CMAKE_COMMAND} -E rm -f *.html *.hhk *.hhp *.hhc *.xml

                COMMAND ${XSLTPROC_BIN} --xinclude --nonet "${DOCBOOK_URL}" "${XML_SOURCE}"

                COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_CURRENT_SOURCE_DIR}/htmlhelp.hhp" "${CMAKE_CURRENT_SOURCE_DIR}/toc.hhc" "${TEMP_DIR}/"
                COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/${IMG_DIR}" "${TEMP_DIR}/${IMG_DIR}"

                COMMAND ${CMAKE_COMMAND} -E rm -f *.hhk *.hhp *.hhc *.xml
                COMMAND ${CMAKE_COMMAND} -E tar cf "${ZIP_OUTPUT}" --format=zip .

                WORKING_DIRECTORY "${TEMP_DIR}"
                DEPENDS "${XML_SOURCE}"
                COMMENT "Generating help bundle for language: ${LANG}"
        )

        list(APPEND ALL_HELP_ZIPS "${ZIP_OUTPUT}")
    endif()
endforeach()
add_custom_target(dvdstyler_docs ALL DEPENDS ${ALL_HELP_ZIPS})
add_custom_command(
        TARGET dvdstyler_docs POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E rm -rf ${ALL_TEMP_DIRS}
        COMMENT "Cleaning up intermediate documentation workspaces..."
)
install(FILES ${ALL_HELP_ZIPS}
        DESTINATION "${DVDSTYLER_DATADIR}/docs"
)
