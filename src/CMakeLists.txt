# Set the minimum version of CMake that can be used
cmake_minimum_required(VERSION 3.22.2 FATAL_ERROR)

# Include the Pico SDK
include(3rdparty/pico-sdk/pico_sdk_init.cmake)

# Initialize the SDK
pico_sdk_init() 

# Include FreeRTOS as library
SET(FREERTOS_KERNEL_PATH ${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/FreeRTOS-Kernel)
include(${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2040/FreeRTOS_Kernel_import.cmake)

# Set the project informations
project(test
        VERSION 1.0.0
        DESCRIPTION "fw-radioTestboard"
        LANGUAGES C CXX ASM)

# Add the source directory
add_subdirectory(src)

# Colorized output project description and version number
if(NOT WIN32)
  string(ASCII 27 Esc)
  set(Reset 		"${Esc}[m")
  set(BoldMagenta 	"${Esc}[1;35m")
endif()

message("${BoldMagenta} ${CMAKE_PROJECT_DESCRIPTION}" 
        " v${CMAKE_PROJECT_VERSION} ${Reset}")