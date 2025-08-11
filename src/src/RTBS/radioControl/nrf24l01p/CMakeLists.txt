# Add subdirectory for core functionality
add_subdirectory(nrf24l01p_core)

# Add libray microcontrollerInterface
add_library(nrf24l01p_mcui STATIC nrf24l01p_mcuInterface.c)

# Add target for the nrf24l01p_mcuInterface
target_link_libraries(nrf24l01p_mcui PUBLIC FreeRTOS-Kernel-Heap4 pico_stdlib hardware_spi nrf24l01p_core)
target_include_directories(nrf24l01p_mcui PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS)
target_include_directories(nrf24l01p_mcui PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/radioControl/nrf24l01p)
target_include_directories(nrf24l01p_mcui PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/radioControl/nrf24l01p/nrf24l01p_core)

# Compile Options
target_compile_options(nrf24l01p_mcui PRIVATE -Wall -Wextra)

# Add libray microcontrollerInterface
add_library(nrf24l01p STATIC nrf24l01p.c)

# Add target for the nrf24l01p
target_link_libraries(nrf24l01p PUBLIC FreeRTOS-Kernel-Heap4 pico_stdlib hardware_spi nrf24l01p_mcui nrf24l01p_core)
target_include_directories(nrf24l01p PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS)
target_include_directories(nrf24l01p PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/radioControl/nrf24l01p)
target_include_directories(nrf24l01p PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/radioControl/nrf24l01p/nrf24l01p_core)

# Compile Options
target_compile_options(nrf24l01p PRIVATE -Wall -Wextra)


