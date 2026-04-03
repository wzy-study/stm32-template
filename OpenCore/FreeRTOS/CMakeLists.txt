set(FreeRTOS_Src ${FreeRTOS_Src} 
# ${CMAKE_CURRENT_SOURCE_DIR}/Source/croutine.c
${CMAKE_CURRENT_SOURCE_DIR}/Source/event_groups.c
${CMAKE_CURRENT_SOURCE_DIR}/Source/list.c
${CMAKE_CURRENT_SOURCE_DIR}/Source/queue.c
${CMAKE_CURRENT_SOURCE_DIR}/Source/stream_buffer.c
${CMAKE_CURRENT_SOURCE_DIR}/Source/tasks.c
${CMAKE_CURRENT_SOURCE_DIR}/Source/timers.c
${CMAKE_CURRENT_SOURCE_DIR}/Source/portable/GCC/ARM_CM4F/port.c
${CMAKE_CURRENT_SOURCE_DIR}/Source/portable/MemMang/heap_4.c
)
set(FreeRTOS_Inc ${FreeRTOS_Inc}
${CMAKE_CURRENT_SOURCE_DIR}/Source/portable/GCC/ARM_CM4F
${CMAKE_CURRENT_SOURCE_DIR}/Source/include
${CMAKE_CURRENT_SOURCE_DIR}
)

add_library(freertos STATIC
    ${FreeRTOS_Src}
)

target_include_directories(freertos PUBLIC
    ${FreeRTOS_Inc}
)

# 或方法2：设置 CMAKE_C_FLAGS
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -mcpu=cortex-m4 -mfloat-abi=hard -mfpu=fpv4-sp-d16 -mthumb")


target_compile_options(freertos PRIVATE
    -Wall
    -Wextra
    -Wno-unused-parameter
)

message(STATUS "==========FreeRTOS=========")