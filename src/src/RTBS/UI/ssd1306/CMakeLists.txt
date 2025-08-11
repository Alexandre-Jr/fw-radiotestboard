# Add libray microcontrollerInterface
add_library(ssd1306_mcui STATIC ssd1306_mcuInterface.c)

# Add subdirectory
add_subdirectory(ssd1306_core)

# Link the project target to the libraries 
target_link_libraries(ssd1306_mcui PRIVATE pico_stdlib hardware_i2c ssd1306_core)

# Link to directory
target_include_directories(ssd1306_mcui PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/UI/ssd1306)
target_include_directories(ssd1306_mcui PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS)


# Compile Options
target_compile_options(ssd1306_mcui PRIVATE -Wall -Wextra)

# Add libray microcontrollerInterface
add_library(ssd1306 STATIC ssd1306.c)

# Link the project target to the libraries 
target_link_libraries(ssd1306 PRIVATE pico_stdlib hardware_i2c ssd1306_mcui ssd1306_core ssd1306_display)

# Link to directory
target_include_directories(ssd1306 PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/UI/ssd1306/ssd1306_core)
target_include_directories(ssd1306 PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/UI/ssd1306)
target_include_directories(ssd1306 PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS)


# Compile Options
target_compile_options(ssd1306 PRIVATE -Wall -Wextra)