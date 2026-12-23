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
    add_executable(time_tests "${vm_dir}/../tests/time_tests.cpp" desktop_host.cpp ${nerpa_vm_sources})
    target_include_directories(time_tests PRIVATE "${vm_dir}")
    add_test(NAME time_tests COMMAND time_tests)

    add_executable(gpio_tests "${vm_dir}/../tests/gpio_tests.cpp" desktop_host.cpp ${nerpa_vm_sources})
    target_include_directories(gpio_tests PRIVATE "${vm_dir}")
    add_test(NAME gpio_tests COMMAND gpio_tests)

    add_executable(array_tests "${vm_dir}/../tests/array_tests.cpp" desktop_host.cpp ${nerpa_vm_sources})
    target_include_directories(array_tests PRIVATE "${vm_dir}")
    add_test(NAME array_tests COMMAND array_tests)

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
