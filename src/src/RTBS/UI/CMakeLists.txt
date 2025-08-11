# Add libray microcontrollerInterface
add_library(UI STATIC UI.c)

# Add subdirectory
add_subdirectory(ssd1306)

# Link the project target to the libraries 
target_link_libraries(UI PUBLIC 
    FreeRTOS-Kernel-Heap4 
    pico_stdlib  
    ssd1306 
    systemController)


# Link to directory
target_include_directories(UI PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/UI/ssd1306)
target_include_directories(UI PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/UI)
target_include_directories(UI PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS)
target_include_directories(UI PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/systemController)


# Compile Options
target_compile_options(UI PRIVATE -Wall -Wextra)