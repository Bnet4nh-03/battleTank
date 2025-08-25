cmake_minimum_required(VERSION 3.10)
project(BattleCitySFML)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set build type if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Compiler-specific options
if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /Od /Zi")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /O2")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3 -DNDEBUG")
endif()

# Find SFML - Try multiple common paths
set(SFML_FOUND FALSE)

# Common SFML paths to try
set(SFML_PATHS
    "E:/download/SFML-2.6.2-windows-gcc-13.1.0-mingw-64-bit/SFML-2.6.2"
    "E:/download/SFML-2.6.2"
    "C:/SFML"
    "C:/SFML-2.6.2"
    "/usr/local"
    "/usr"
)

foreach(SFML_PATH ${SFML_PATHS})
    if(EXISTS "${SFML_PATH}/lib/cmake/SFML")
        set(SFML_DIR "${SFML_PATH}/lib/cmake/SFML")
        message(STATUS "Found SFML at: ${SFML_DIR}")
        break()
    endif()
endforeach()

# Try to find SFML
find_package(SFML 2.5 COMPONENTS system window graphics audio QUIET)

if(NOT SFML_FOUND)
    message(STATUS "SFML not found automatically, trying manual search...")

    # Manual SFML setup for common cases
    if(WIN32)
        # Try to find SFML manually
        foreach(SFML_PATH ${SFML_PATHS})
            if(EXISTS "${SFML_PATH}/include/SFML")
                set(SFML_INCLUDE_DIR "${SFML_PATH}/include")
                set(SFML_LIBRARY_DIR "${SFML_PATH}/lib")

                # Check for libraries
                if(EXISTS "${SFML_LIBRARY_DIR}/libsfml-graphics.a" OR EXISTS "${SFML_LIBRARY_DIR}/sfml-graphics.lib")
                    set(SFML_FOUND TRUE)
                    message(STATUS "Found SFML manually at: ${SFML_PATH}")
                    break()
                endif()
            endif()
        endforeach()
    endif()
endif()

# Source files
file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE HEADERS "include/*.hpp")

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link SFML libraries
if(SFML_FOUND)
    if(TARGET sfml-system)
        # Modern SFML with targets
        target_link_libraries(${PROJECT_NAME} PRIVATE
            sfml-system
            sfml-window
            sfml-graphics
            sfml-audio
        )
    else()
        # Manual SFML linking
        target_include_directories(${PROJECT_NAME} PRIVATE ${SFML_INCLUDE_DIR})
        target_link_directories(${PROJECT_NAME} PRIVATE ${SFML_LIBRARY_DIR})

        if(WIN32)
            target_link_libraries(${PROJECT_NAME} PRIVATE
                sfml-system-s
                sfml-window-s
                sfml-graphics-s
                sfml-audio-s
                opengl32
                winmm
                gdi32
            )
        else()
            target_link_libraries(${PROJECT_NAME} PRIVATE
                sfml-system
                sfml-window
                sfml-graphics
                sfml-audio
            )
        endif()
    endif()
else()
    message(FATAL_ERROR "SFML not found! Please install SFML or set SFML_DIR manually.")
endif()

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Create directories at configure time
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin/assets)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin/assets/fonts)

# Copy assets if they exist
if(EXISTS ${CMAKE_SOURCE_DIR}/assets)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        ${CMAKE_BINARY_DIR}/bin/assets
        COMMENT "Copying assets to build directory"
    )
endif()

# Copy SFML DLLs on Windows (only if using dynamic linking)
if(WIN32 AND TARGET sfml-system)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-system> $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-window> $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-graphics> $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-audio> $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMENT "Copying SFML DLLs to output directory"
    )
endif()

# Print build information
message(STATUS "")
message(STATUS "========================================")
message(STATUS "    Battle City Build Configuration")
message(STATUS "========================================")
message(STATUS "Project Name: ${PROJECT_NAME}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
if(SFML_FOUND)
    if(SFML_DIR)
        message(STATUS "SFML Directory: ${SFML_DIR}")
    else()
        message(STATUS "SFML: Found manually")
    endif()
else()
    message(STATUS "SFML: NOT FOUND")
endif()
message(STATUS "")
message(STATUS "Game Features:")
message(STATUS "  ✓ Single Player with A* AI")
message(STATUS "  ✓ Two Player local multiplayer")
message(STATUS "  ✓ Map Editor")
message(STATUS "  ✓ High Score System")
message(STATUS "  ✓ Bullet vs Bullet collision")
message(STATUS "  ✓ Destructible walls")
message(STATUS "")
message(STATUS "Controls:")
message(STATUS "  Player 1: WASD + Space")
message(STATUS "  Player 2: Arrow Keys + Enter")
message(STATUS "  Menu: Arrow keys/WASD + Enter")
message(STATUS "  ESC: Pause/Resume or return to menu")
message(STATUS "========================================")
