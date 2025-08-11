# Add the main.c file
add_executable(fw-radiotestboard main.c)


# Add the include directories
add_subdirectory(RTBS)

# Link the project target to the libraries
target_link_libraries(fw-radiotestboard PRIVATE 
   RTBS)

target_include_directories(fw-radiotestboard PRIVATE ${CMAKE_SOURCE_DIR}/include/RTBS)
target_include_directories(fw-radiotestboard PRIVATE ${CMAKE_SOURCE_DIR}/include/RTBS/radioControl/nrf24l01p)

# Enable USB output and disable UART output
pico_enable_stdio_usb(fw-radiotestboard 1)
pico_enable_stdio_uart(fw-radiotestboard 0)

# Create map/bin/hex/uf2 file etc.
pico_add_extra_outputs(fw-radiotestboard)

# Move .uf2 file to dist/ directory
add_custom_command(
   TARGET fw-radiotestboard POST_BUILD  
   COMMAND ${CMAKE_COMMAND} -E rename
   ${CMAKE_BINARY_DIR}/src/fw-radiotestboard.uf2
  ${CMAKE_SOURCE_DIR}/dist/fw-radiotestboard.uf2)