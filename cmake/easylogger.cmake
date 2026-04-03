option(USE_ELOG_FILE "Enable logging file" OFF)
option(USE_ELOG_FLASH "Enable logging flash" OFF)

set(Elog_DIR ${PROJ_PATH}/OpenCore/easylogger)

set(Elog_Inc ${Elog_Inc}
    ${Elog_DIR}/inc
)
set(Elog_Src ${Elog_Src}
    ${Elog_DIR}/port/elog_port.c
    ${Elog_DIR}/src/elog_async.c
    ${Elog_DIR}/src/elog_buf.c
    ${Elog_DIR}/src/elog_utils.c
    ${Elog_DIR}/src/elog.c
)

if(USE_ELOG_FILE)
    set(Elog_Inc ${Elog_Inc}
        ${Elog_DIR}/plugins/file
    )
    set(Elog_Src ${Elog_Src}
        ${Elog_DIR}/plugins/file/elog_file_port.c
        ${Elog_DIR}/plugins/file/elog_file.c 
    )
endif()

if(USE_ELOG_FLASH)
    set(Elog_Inc ${Elog_Inc}
        ${Elog_DIR}/plugins/flash
    )
    set(Elog_Src ${Elog_Src}
        ${Elog_DIR}/plugins/flash/elog_flash_port.c
        ${Elog_DIR}/plugins/file/elog_flash.c
    )
endif()

message(STATUS "==========easylogger===========")

