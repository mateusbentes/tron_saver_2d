cmake_minimum_required(VERSION 3.10)
project(tron_saver_2d C)

set(CMAKE_C_STANDARD 99)

find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS} src)

# Platform-specific configurations
if(WIN32)
    # Windows-specific configurations
    add_definitions(-DWIN32_LEAN_AND_MEAN)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/windows)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/windows)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/windows)

    # Create a Windows screensaver
    add_executable(tron_saver_2d_win
        src/main.c
        src/bike.c
        src/render.c
        src/grid.c
    )

    target_link_libraries(tron_saver_2d_win ${SDL2_LIBRARIES})

    # Install the screensaver
    install(TARGETS tron_saver_2d_win DESTINATION bin)
    install(FILES ${CMAKE_SOURCE_DIR}/tron_saver_2d.scr DESTINATION bin)

elseif(APPLE)
    # macOS-specific configurations
    set(CMAKE_OSX_ARCHITECTURES "x86_64;arm64")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.12")
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/macos)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/macos)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/macos)

    # Create a macOS screensaver
    add_executable(tron_saver_2d_mac
        src/main.c
        src/bike.c
        src/render.c
        src/grid.c
    )

    target_link_libraries(tron_saver_2d_mac ${SDL2_LIBRARIES})

    # Install the screensaver
    install(TARGETS tron_saver_2d_mac DESTINATION bin)
    install(FILES ${CMAKE_SOURCE_DIR}/tron_saver_2d.saver DESTINATION bin)

else()
    # Linux-specific configurations
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/linux)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/linux)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/linux)

    # Create a Linux screensaver
    add_executable(tron_saver_2d_linux
        src/main.c
        src/bike.c
        src/render.c
        src/grid.c
    )

    target_link_libraries(tron_saver_2d_linux ${SDL2_LIBRARIES})

    # Install the screensaver
    install(TARGETS tron_saver_2d_linux DESTINATION bin)
    install(FILES ${CMAKE_SOURCE_DIR}/tron_saver_2d.desktop DESTINATION share/applications)

endif()
