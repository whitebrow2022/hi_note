if(NOT DEFINED BASIC_FUNCTION_LOADED)
    set(BASIC_FUNCTION_LOADED TRUE)

    # parse version key value
    function(parse_key_value_version_file  version_input_file product_name)
        file(READ "${version_input_file}" file_content)

        string(REPLACE "\r\n" "\n" file_content "${file_content}")
        string(REPLACE "\r" "\n" file_content "${file_content}")
        string(REPLACE "\n" ";" lines "${file_content}")

        foreach(line IN LISTS lines)
            if(line STREQUAL "")
                continue()
            endif()

            string(FIND "${line}" "=" equal_index)
            if(equal_index EQUAL -1)
                message(STATUS "Skipping invalid line: ${line}")
                continue()
            endif()

            string(SUBSTRING "${line}" 0 ${equal_index} key)
            math(EXPR value_start "${equal_index} + 1")
            string(SUBSTRING "${line}" ${value_start} -1 value)

            string(STRIP "${key}" key)
            string(STRIP "${value}" value)

            message(STATUS "Parsed KEY='${key}', VALUE='${value}'")

            set(new_key_name "${product_name}_${key}")
            set(${new_key_name} "${value}" PARENT_SCOPE)
        endforeach()
    endfunction()

endif()
