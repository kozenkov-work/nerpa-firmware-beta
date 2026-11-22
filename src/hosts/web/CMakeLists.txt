cmake_minimum_required(VERSION 3.15)
project(nerpa_web LANGUAGES CXX)

if(NOT EMSCRIPTEN)
    message(FATAL_ERROR "Configure with emcmake. See hosts/web/README.md.")
endif()

set(vm_dir "${CMAKE_CURRENT_SOURCE_DIR}/../..")

add_executable(nerpa_web
    main.cpp
    host.cpp
    "${vm_dir}/vm.cpp"
    "${vm_dir}/stack.cpp"
    "${vm_dir}/value.cpp"
    "${vm_dir}/tokenizer.cpp"
)
target_include_directories(nerpa_web PRIVATE "${vm_dir}")
set_target_properties(nerpa_web PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    SUFFIX ".mjs"
)

target_compile_options(nerpa_web PRIVATE -fexceptions)
target_link_options(nerpa_web PRIVATE
    -fexceptions
    --no-entry
    -sASYNCIFY=1
    -sMODULARIZE=1
    -sEXPORT_ES6=1
    -sENVIRONMENT=web,worker
    -sALLOW_MEMORY_GROWTH=1
    "-sEXPORTED_FUNCTIONS=['_nerpa_load_program','_nerpa_step','_nerpa_last_error']"
    "-sEXPORTED_RUNTIME_METHODS=['ccall']"
)

install(FILES
    "$<TARGET_FILE:nerpa_web>"
    "$<TARGET_FILE_DIR:nerpa_web>/nerpa_web.wasm"
    DESTINATION .
)
