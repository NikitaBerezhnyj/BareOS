cmake_minimum_required(VERSION 3.21)

set(TOOL_HINTS "C:/Program Files/LLVM/bin" "C:/Program Files/NASM" "C:/Program Files/qemu")
foreach(tool clang ld.lld nasm qemu-system-i386 qemu-img)
    string(MAKE_C_IDENTIFIER ${tool} var)
    find_program(${var} ${tool} HINTS ${TOOL_HINTS})
    if(NOT ${var})
        message(FATAL_ERROR "'${tool}' not found. See README for install commands.")
    endif()
endforeach()

set(CMAKE_C_COMPILER ${clang})
set(CMAKE_C_COMPILER_TARGET i686-elf)
set(CMAKE_ASM_NASM_COMPILER ${nasm})
set(CMAKE_ASM_NASM_OBJECT_FORMAT elf32)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
project(BareOS C ASM_NASM)

file(GLOB KERNEL_SOURCES CONFIGURE_DEPENDS source/*.c)
add_library(kernel OBJECT ${KERNEL_SOURCES} source/kernel.asm)
target_compile_options(kernel PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-ffreestanding -fno-pie -fno-stack-protector -nostdlib -O0>)

set(KERNEL_BIN ${CMAKE_BINARY_DIR}/kernel.bin)
add_custom_command(OUTPUT ${KERNEL_BIN}
    COMMAND ${ld_lld} -m elf_i386 --oformat binary -nostdlib -T ${CMAKE_SOURCE_DIR}/source/link.ld
            -o ${KERNEL_BIN} $<TARGET_OBJECTS:kernel>
    DEPENDS kernel source/link.ld
    COMMAND_EXPAND_LISTS VERBATIM)

set(BOOT_IMAGE ${CMAKE_BINARY_DIR}/boot.img)
add_custom_command(OUTPUT ${BOOT_IMAGE}
    COMMAND ${CMAKE_COMMAND} -DNASM=${nasm} -DBOOT_DIR=${CMAKE_SOURCE_DIR}/source/boot
            -DWORK_DIR=${CMAKE_BINARY_DIR} -P ${CMAKE_SOURCE_DIR}/cmake/boot_image.cmake
    DEPENDS ${KERNEL_BIN} source/boot/stage1.asm source/boot/stage2.asm source/boot/image.asm cmake/boot_image.cmake
    VERBATIM)
add_custom_target(boot_image ALL DEPENDS ${BOOT_IMAGE})

set(DATA_IMAGE ${CMAKE_BINARY_DIR}/data.img)
add_custom_target(data_image ALL
    COMMAND ${CMAKE_COMMAND} -DQEMU_IMG=${qemu_img} -DFILE=${DATA_IMAGE} -P ${CMAKE_SOURCE_DIR}/cmake/data_image.cmake
    VERBATIM)

add_custom_target(run
    COMMAND ${qemu_system_i386} -drive file=${BOOT_IMAGE},format=raw,if=ide,index=0
                                -drive file=${DATA_IMAGE},format=raw,if=ide,index=1
    DEPENDS boot_image data_image
    USES_TERMINAL VERBATIM)

enable_testing()
find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_test(NAME build COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target boot_image)
add_test(NAME smoke COMMAND ${Python3_EXECUTABLE} -I ${CMAKE_SOURCE_DIR}/tests/smoke.py
         ${qemu_system_i386} ${BOOT_IMAGE} ${CMAKE_BINARY_DIR})
set_tests_properties(build PROPERTIES FIXTURES_SETUP boot_image)
set_tests_properties(smoke PROPERTIES FIXTURES_REQUIRED boot_image TIMEOUT 600)
