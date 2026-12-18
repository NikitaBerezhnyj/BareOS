set(MAX_KERNEL 0x60000)

function(assemble)
    execute_process(COMMAND ${NASM} -f bin ${ARGN} WORKING_DIRECTORY ${WORK_DIR}
                    RESULT_VARIABLE status ERROR_VARIABLE errors)
    if(status)
        message(FATAL_ERROR "nasm ${ARGN} failed:\n${errors}")
    endif()
endfunction()

function(sectors file out_sectors)
    file(SIZE ${file} size)
    math(EXPR count "(${size} + 511) / 512")
    set(${out_sectors} ${count} PARENT_SCOPE)
endfunction()

file(SIZE ${WORK_DIR}/kernel.bin kernel_size)
math(EXPR max_kernel "${MAX_KERNEL}")
if(kernel_size GREATER max_kernel)
    message(FATAL_ERROR "kernel is ${kernel_size} bytes, the loader takes at most ${max_kernel}")
endif()
sectors(${WORK_DIR}/kernel.bin kernel_sectors)

assemble(${BOOT_DIR}/stage2.asm -o stage2.bin)
sectors(${WORK_DIR}/stage2.bin stage2_sectors)
math(EXPR kernel_lba "1 + ${stage2_sectors}")
assemble(${BOOT_DIR}/stage2.asm -dKERNEL_SECTORS=${kernel_sectors} -dKERNEL_LBA=${kernel_lba} -o stage2.bin)

assemble(${BOOT_DIR}/stage1.asm -dSTAGE2_SECTORS=${stage2_sectors} -o stage1.bin)
file(SIZE ${WORK_DIR}/stage1.bin stage1_size)
if(NOT stage1_size EQUAL 512)
    message(FATAL_ERROR "stage1.bin must be exactly 512 bytes")
endif()

file(SIZE ${WORK_DIR}/stage2.bin stage2_size)
math(EXPR stage2_pad "${stage2_sectors} * 512 - ${stage2_size}")
math(EXPR kernel_pad "${kernel_sectors} * 512 - ${kernel_size}")
assemble(${BOOT_DIR}/image.asm -dSTAGE2_PAD=${stage2_pad} -dKERNEL_PAD=${kernel_pad} -o boot.img)
