# Add libray microcontrollerInterface
add_library(ssd1306_core STATIC ssd1306_core.c)

# Link the project target to the libraries 
target_link_libraries(ssd1306_core PUBLIC)

# Link to directory
target_include_directories(ssd1306_core PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/UI/ssd1306/ssd1306_core)
target_include_directories(ssd1306_core PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS)


# Compile Options
target_compile_options(ssd1306_core PRIVATE -Wall -Wextra)

# Add libray microcontrollerInterface
add_library(ssd1306_display STATIC ssd1306_display.c)

# Link the project target to the libraries 
target_link_libraries(ssd1306_display PUBLIC ssd1306_core)

# Link to directory
target_include_directories(ssd1306_display PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/UI/ssd1306/ssd1306_core)
target_include_directories(ssd1306_display PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS)


# Compile Options
target_compile_options(ssd1306_display PRIVATE -Wall -Wextra)