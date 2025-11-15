cmake_minimum_required(VERSION 3.10)
project(MiniDJ)

set(CMAKE_CXX_STANDARD 14)
enable_testing()

# 可执行文件也必须叫 MiniDJ
add_executable(MiniDJ main.cpp Song.cpp)  

set(TEST_CASES 1 2 3 4 5 6 7 8)
foreach(TEST_NUM ${TEST_CASES})
    add_test(
        NAME test_${TEST_NUM}
        COMMAND ${CMAKE_COMMAND} -E compare_files
            ${CMAKE_CURRENT_SOURCE_DIR}/testcases/expected_${TEST_NUM}.txt
            ${CMAKE_CURRENT_BINARY_DIR}/output_${TEST_NUM}.txt
    )
    add_test(
        NAME run_test_${TEST_NUM}
        COMMAND sh -c "$<TARGET_FILE:MiniDJ> < ${CMAKE_CURRENT_SOURCE_DIR}/testcases/input_${TEST_NUM}.txt > ${CMAKE_CURRENT_BINARY_DIR}/output_${TEST_NUM}.txt 2>&1"
    )
    set_tests_properties(test_${TEST_NUM} PROPERTIES DEPENDS run_test_${TEST_NUM})
    set_tests_properties(run_test_${TEST_NUM} PROPERTIES TIMEOUT 10)
    set_tests_properties(test_${TEST_NUM} PROPERTIES TIMEOUT 5)
endforeach()