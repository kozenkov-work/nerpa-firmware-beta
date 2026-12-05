cmake_minimum_required(VERSION 3.15)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(nerpa LANGUAGES CXX)
    include(CTest)
endif()

set(vm_dir "${CMAKE_CURRENT_SOURCE_DIR}/../..")
include("${vm_dir}/vm/sources.cmake")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(nerpa
    main.cpp
    desktop_host.cpp
    ${nerpa_vm_sources}
)

target_include_directories(nerpa PRIVATE "${vm_dir}")
set_target_properties(nerpa PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

if(MSVC)
    target_compile_options(nerpa PRIVATE /W4)
else()
    target_compile_options(nerpa PRIVATE -Wall -Wextra -pedantic)
endif()

if(BUILD_TESTING)
    add_executable(vm_tests
        "${vm_dir}/../tests/vm_tests.cpp"
        "${vm_dir}/legacy/stack.cpp"
        "${vm_dir}/legacy/value.cpp"
        "${vm_dir}/legacy/tokenizer.cpp"
        "${vm_dir}/legacy/vm.cpp"
        desktop_host.cpp
    )
    target_include_directories(vm_tests PRIVATE "${vm_dir}")
    if(MSVC)
        target_compile_options(vm_tests PRIVATE /W4)
    else()
        target_compile_options(vm_tests PRIVATE -Wall -Wextra -pedantic)
    endif()
    add_test(NAME vm_tests COMMAND vm_tests)
endif()
