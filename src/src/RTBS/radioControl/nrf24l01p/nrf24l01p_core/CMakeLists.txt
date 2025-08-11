# Add libray microcontrollerInterface
add_library(nrf24l01p_core STATIC nrf24l01p_core.c)

# Link to directory
target_include_directories(nrf24l01p_core PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/radioControl/nrf24l01p/nrf24l01p_core)

# Compile Options
target_compile_options(nrf24l01p_core PRIVATE -Wall -Wextra)