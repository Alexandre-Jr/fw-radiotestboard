# Add libray microcontrollerInterface
add_library(RTBS STATIC RTBS.c)

# Add subdirectory
add_subdirectory(radioControl)
add_subdirectory(UI)
add_subdirectory(systemApps)
add_subdirectory(systemController)

# Link the project target to the libraries 
target_link_libraries(RTBS PUBLIC 
    FreeRTOS-Kernel-Heap4 
    pico_stdlib
    radioControl 
    UI 
    systemController)

# Link to directory
target_include_directories(RTBS PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/)


# Compile Options
target_compile_options(RTBS PRIVATE -Wall -Wextra)