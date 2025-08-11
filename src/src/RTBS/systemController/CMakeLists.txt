# Add libray microcontrollerInterface
add_library(systemController STATIC systemController.c)

# Link the project target to the libraries 
target_link_libraries(systemController PUBLIC 
    FreeRTOS-Kernel-Heap4 
    pico_stdlib radioControl 
    UI 
    app_pingpong_test 
    app_outBoardPingpong_test
    app_testSelector
    app_packageLoss_test)

# Link to directory
target_include_directories(systemController PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/systemController/)
target_include_directories(systemController PUBLIC ${CMAKE_SOURCE_DIR}/include/RTBS/systemApps/)



# Compile Options
target_compile_options(systemController PRIVATE -Wall -Wextra)