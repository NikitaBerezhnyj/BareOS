if(NOT EXISTS ${FILE})
    execute_process(COMMAND ${QEMU_IMG} create -f raw ${FILE} 1M COMMAND_ERROR_IS_FATAL ANY)
endif()
