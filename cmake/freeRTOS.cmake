set(FreeRTOS_DIR ${CMAKE_SOURCE_DIR}/OpenCore/FreeRTOS)

set(FreeRTOS_Src ${FreeRTOS_Src} 
# ${CMAKE_CURRENT_SOURCE_DIR}/Source/croutine.c
${FreeRTOS_DIR}/Source/event_groups.c
${FreeRTOS_DIR}/Source/list.c
${FreeRTOS_DIR}/Source/queue.c
${FreeRTOS_DIR}/Source/stream_buffer.c
${FreeRTOS_DIR}/Source/tasks.c
${FreeRTOS_DIR}/Source/timers.c
${FreeRTOS_DIR}/Source/portable/GCC/ARM_CM4F/port.c
${FreeRTOS_DIR}/Source/portable/MemMang/heap_4.c
)

set(FreeRTOS_Inc ${FreeRTOS_Inc}
${FreeRTOS_DIR}/Source/portable/GCC/ARM_CM4F
${FreeRTOS_DIR}/Source/include
${FreeRTOS_DIR}
)
message(STATUS "========freeRTOS=========")