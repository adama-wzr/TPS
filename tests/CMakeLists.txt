# Find all matching tests
file(GLOB CASE_DIRS LIST_DIRECTORIES true ${CMAKE_CURRENT_SOURCE_DIR}/cases/*)

foreach(dir ${CASE_DIRS})
    if(EXISTS ${dir}/expected.txt)
        get_filename_component(case_name ${dir} NAME)
        add_test(
            NAME ${case_name}
            COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/run_case.sh ${dir} $<TARGET_FILE:TPS-main>
        )
    endif()
endforeach()
