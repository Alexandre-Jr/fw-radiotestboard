# Add libray microcontrollerInterface
add_library(radioControl STATIC radioControl.c)

# Add subdirectory
add_subdirectory(nrf24l01p)

# Link the project target to the libraries 
target_link_libraries(radioControl PUBLIC 
    FreeRTOS-Kernel-Heap4 
    pico_stdlib 
    hardware_spi 
    hardware_i2c 
    systemController
    nrf24l01p 
    nrf24l01p_core)


# Link to directory
target_include_directories(radioControl PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/radioControl/nrf24l01p)
target_include_directories(radioControl PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/radioControl)
target_include_directories(radioControl PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS)
target_include_directories(radioControl PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/systemController)

# Compile Options
target_compile_options(radioControl PRIVATE -Wall -Wextra)