cmake_minimum_required(VERSION 3.22)
# Setup cmake module path and compiler settings
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake")
message("Build type: "              ${CMAKE_BUILD_TYPE})
set(CMAKE_C_STANDARD                11)
set(CMAKE_C_STANDARD_REQUIRED       ON)
set(CMAKE_C_EXTENSIONS              ON)
set(CMAKE_CXX_STANDARD              17)
set(CMAKE_CXX_STANDARD_REQUIRED     ON)
set(CMAKE_CXX_EXTENSIONS            ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS	ON)
set(PROJ_PATH                       ${CMAKE_CURRENT_SOURCE_DIR})
set(CMAKE_TOOLCHAIN_FILE			gcc-arm-none-eabi)


# Project Name    --- MUST EDIT ---
project(CMake-Template)
enable_language(C CXX ASM)

option(USE_FREERTOS "Use FreeRTOS" ON)
option(USE_EASYLOG "Use EasyLogger" ON)
# option(USE_LWIP "Use LwIP network stack" OFF)
# option(USE_FATFS "Use FatFS file system" OFF)
# option(DEBUG_MODE "Enable debug features" ON)

# Linker File     --- MUST EDIT ---
set(linker_script_SRC               ${PROJ_PATH}/Core/STM32F407XX_FLASH.ld)
set(EXECUTABLE                      ${CMAKE_PROJECT_NAME})

# MCU Parameters - I am storing all created profiles. Pick one to use.
# include(STM32G431xx_HAL_PARA)
# include(STM32L432xx_HAL_PARA)
include(STM32F407xx_HAL_PARA)
# USE .\getIncludeList.sh and .\getSourceList.sh to generate file list
# Include List, Source List, and MCU Sepecific Setting
# Must Update these files in cmake/ when adding new source files
include(SourceList)
include(IncludePath)

if(USE_FREERTOS)
	# add_subdirectory(FreeRTOS)
	include(freeRTOS)
	set(source_list ${source_list}  ${FreeRTOS_Src})
	set(include_list ${include_list} ${FreeRTOS_Inc})
endif()

if(USE_EASYLOG)
	include(easylogger)
	set(source_list ${source_list} ${Elog_Src})
	set(include_list ${include_list} ${Elog_Inc})
endif()

# Executable files
add_executable(${EXECUTABLE} ${source_list})

# if(USE_FREERTOS)
	# target_link_libraries(${EXECUTABLE} PRIVATE freertos c m)

# endif()

target_link_libraries(${EXECUTABLE} PRIVATE c m)
# Include paths
target_include_directories(${EXECUTABLE} PRIVATE ${include_list})

# Project symbols
target_compile_definitions(${EXECUTABLE} PRIVATE ${compiler_define})

# Compiler options
target_compile_options(${EXECUTABLE} PRIVATE
	${CPU_PARAMETERS}
	-Wall
	-Wpedantic
	-Wno-unused-parameter
)

# Linker options
target_link_options(${EXECUTABLE} PRIVATE
	-T${linker_script_SRC}
	${CPU_PARAMETERS}
	-Wl,-Map=${CMAKE_PROJECT_NAME}.map
	--specs=nosys.specs
	#-u _printf_float                # STDIO float formatting support
	-Wl,--start-group
	-lc
	-lm
	-lstdc++
	-lsupc++
	-Wl,--end-group
	-Wl,--print-memory-usage
)

# Execute post-build to print size
add_custom_command(TARGET ${EXECUTABLE} POST_BUILD
	COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${EXECUTABLE}>
)

# Convert output to hex and binary
add_custom_command(TARGET ${EXECUTABLE} POST_BUILD
	COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${EXECUTABLE}> ${EXECUTABLE}.hex
)

# Convert to bin file -> add conditional check?
add_custom_command(TARGET ${EXECUTABLE} POST_BUILD
	COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${EXECUTABLE}> ${EXECUTABLE}.bin
)