# This file is part of Desktop App Toolkit,
# a set of libraries for developing nice desktop applications.
#
# For license and copyright information please follow this link:
# https://github.com/desktop-app/legal/blob/master/LEGAL

function(target_add_resource target_name)
    set(list ${ARGN})
    target_sources(${target_name} PRIVATE ${list})
    get_target_property(existing_resources ${target_name} RESOURCE)
    if (NOT "${existing_resources}" STREQUAL "existing_resources-NOTFOUND")
        foreach(existing ${existing_resources})
            list(APPEND list ${existing})
        endforeach()
    endif()
    set_target_properties(${target_name} PROPERTIES RESOURCE "${list}")
endfunction()

function(target_prepare_qrc target_name)
    if (WIN32 AND DESKTOP_APP_EXTERNAL_RCC AND "${target_name}" STREQUAL "Telegram")
        if (TARGET Qt::rcc)
            set(rcc_tool Qt::rcc)
        elseif (TARGET Qt${QT_VERSION_MAJOR}::rcc)
            set(rcc_tool Qt${QT_VERSION_MAJOR}::rcc)
        else()
            set(rcc_tool "${qt_loc}/bin/rcc.exe")
        endif()

        set(rcc_flags --binary)
        get_target_property(autorcc_options ${target_name} AUTORCC_OPTIONS)
        if (autorcc_options)
            list(APPEND rcc_flags ${autorcc_options})
        endif()

        set(qrc_files)
        get_target_property(list ${target_name} SOURCES)
        foreach (entry ${list})
            get_source_file_property(skip_autogen ${entry} SKIP_AUTOGEN)
            if (NOT ${entry} MATCHES "\\.qrc$" OR skip_autogen)
                continue()
            endif()
            list(APPEND qrc_files ${entry})
        endforeach()
        if (NOT qrc_files)
            return()
        endif()

        set_source_files_properties(${qrc_files} PROPERTIES HEADER_FILE_ONLY TRUE)

        set(rcc_dir "${CMAKE_BINARY_DIR}/external_rcc")
        set(rcc_outputs)
        foreach (qrc_file ${qrc_files})
            set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${qrc_file}")
            get_filename_component(qrc_name "${qrc_file}" NAME_WE)
            get_filename_component(qrc_dir_path "${qrc_file}" DIRECTORY)
            set(rcc_path "${rcc_dir}/${qrc_name}.rcc")

            file(READ "${qrc_file}" qrc_content)
            string(REGEX MATCHALL "<file[^>]*>[^<]+</file>" qrc_entries "${qrc_content}")
            set(qrc_deps "${qrc_file}")
            foreach (qrc_entry ${qrc_entries})
                string(REGEX REPLACE "^<file[^>]*>([^<]+)</file>$" "\\1" rel_path "${qrc_entry}")
                string(STRIP "${rel_path}" rel_path)
                list(APPEND qrc_deps "${qrc_dir_path}/${rel_path}")
            endforeach()

            add_custom_command(OUTPUT ${rcc_path}
                DEPENDS ${qrc_deps}
                COMMAND ${CMAKE_COMMAND} -E make_directory "${rcc_dir}"
                COMMAND ${rcc_tool} ${rcc_flags} -o ${rcc_path} ${qrc_file}
                COMMENT "Compiling external resource ${qrc_name}.rcc"
                COMMAND_EXPAND_LISTS VERBATIM
            )
            list(APPEND rcc_outputs ${rcc_path})
        endforeach()

        set(rcc_target "${target_name}_external_rcc")
        add_custom_target(${rcc_target} DEPENDS ${rcc_outputs})
        add_dependencies(${target_name} ${rcc_target})
        target_compile_definitions(${target_name} PRIVATE DESKTOP_APP_EXTERNAL_RCC)

        add_custom_command(TARGET ${target_name}
            POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${target_name}>/resources"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${rcc_outputs} "$<TARGET_FILE_DIR:${target_name}>/resources"
            COMMENT "Copying external .rcc files to $<TARGET_FILE_DIR:${target_name}>/resources"
            COMMAND_EXPAND_LISTS VERBATIM
        )
        return()
    endif()

    if (NOT APPLE)
        set_target_properties(${target_name} PROPERTIES AUTORCC ON)
    else()
        set(rcc_flags --binary "$<TARGET_PROPERTY:${target_name},AUTORCC_OPTIONS>")

        set(qrc_files)
        get_target_property(list ${target_name} SOURCES)
        foreach (entry ${list})
            get_source_file_property(skip_autogen ${entry} SKIP_AUTOGEN)
            if (NOT ${entry} MATCHES "\\.qrc$" OR skip_autogen)
                continue()
            endif()
            list(APPEND qrc_files ${entry})
        endforeach()
        if (NOT qrc_files)
            return()
        endif()
        set(rcc_file ${target_name}.rcc)
        set(rcc_path "${CMAKE_BINARY_DIR}/${rcc_file}")
        source_group(TREE ${CMAKE_BINARY_DIR} PREFIX Resources FILES ${rcc_path})
        add_custom_command(OUTPUT ${rcc_path}
            DEPENDS ${qrc_files}
            COMMAND Qt::rcc ${rcc_flags} -o ${rcc_path} ${qrc_files}
            COMMAND_EXPAND_LISTS VERBATIM
        )
        target_add_resource(${target_name} ${rcc_path})
    endif()
endfunction()
