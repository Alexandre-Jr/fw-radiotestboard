# Add libray
add_library(app_pingpong_test STATIC app_pingpong_test.c)

# Link the project target to the libraries 
target_link_libraries(app_pingpong_test PUBLIC 
    FreeRTOS-Kernel-Heap4 
    pico_stdlib 
    hardware_spi 
    hardware_i2c 
    radioControl 
    nrf24l01p 
    nrf24l01p_core 
    UI 
    ssd1306 
    ssd1306_core 
    systemController)

# Link to directory
target_include_directories(app_pingpong_test PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS//)
target_include_directories(app_pingpong_test PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/systemController/)
target_include_directories(app_pingpong_test PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/systemApps/)

# Add libray
add_library(app_outBoardPingpong_test STATIC app_outBoardPingpong_test.c)

# Link the project target to the libraries 
target_link_libraries(app_outBoardPingpong_test PUBLIC 
    FreeRTOS-Kernel-Heap4 
    pico_stdlib 
    hardware_spi 
    hardware_i2c 
    radioControl 
    nrf24l01p 
    nrf24l01p_core 
    UI 
    ssd1306 
    ssd1306_core 
    systemController)

# Link to directory
target_include_directories(app_outBoardPingpong_test PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS//)
target_include_directories(app_outBoardPingpong_test PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/systemController/)
target_include_directories(app_outBoardPingpong_test PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/systemApps/)

# Compile Options
target_compile_options(app_outBoardPingpong_test PRIVATE -Wall -Wextra)


# Add libray
add_library(app_testSelector STATIC app_testSelector.c)

# Link the project target to the libraries 
target_link_libraries(app_testSelector PUBLIC 
    FreeRTOS-Kernel-Heap4 
    pico_stdlib 
    hardware_spi 
    hardware_i2c 
    radioControl 
    nrf24l01p 
    nrf24l01p_core 
    UI 
    ssd1306 
    ssd1306_core 
    systemController)

# Link to directory
target_include_directories(app_testSelector PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS//)
target_include_directories(app_testSelector PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/systemController/)
target_include_directories(app_testSelector PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/systemApps/)


# Compile Options
target_compile_options(app_testSelector PRIVATE -Wall -Wextra)

# Add libray
add_library(app_packageLoss_test STATIC app_packageLoss_test.c)

# Link the project target to the libraries 
target_link_libraries(app_packageLoss_test PUBLIC 
    FreeRTOS-Kernel-Heap4 
    pico_stdlib 
    hardware_spi 
    hardware_i2c 
    radioControl 
    nrf24l01p 
    nrf24l01p_core 
    UI 
    ssd1306 
    ssd1306_core 
    systemController)

# Link to directory
target_include_directories(app_packageLoss_test PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS//)
target_include_directories(app_packageLoss_test PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/systemController/)
target_include_directories(app_packageLoss_test PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/systemApps/)



# Compile Options
target_compile_options(app_packageLoss_test PRIVATE -Wall -Wextra)



