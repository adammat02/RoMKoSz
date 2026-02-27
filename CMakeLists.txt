cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -u _printf_float")

# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME projektSR)

# Include toolchain file
include("cmake/gcc-arm-none-eabi.cmake")

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
    Core/Src/quad_motor.c
    Core/Src/lis3mdl.c
    Core/Src/lsm6ds3tr.c
    Core/Src/quad_motor.c
    Core/Src/tof_vl53l0x.c
    Core/Src/ultrasonic.c
    Core/Src/encoders.c
    Core/Src/mecanum.c
    Core/Src/filter.c
    Core/Src/pid.c
    Core/Src/bypassing.c
    Core/Src/hacontrol.c
    Core/Src/rpi_communication.c
    Core/Src/bat.c
    Core/Src/drive.c
    Drivers/VL53L0X/core/src/vl53l0x_api.c
    Drivers/VL53L0X/core/src/vl53l0x_api_calibration.c
    Drivers/VL53L0X/core/src/vl53l0x_api_core.c
    Drivers/VL53L0X/core/src/vl53l0x_api_ranging.c
    Drivers/VL53L0X/core/src/vl53l0x_api_strings.c
    Drivers/VL53L0X/platform/src/vl53l0x_platform.c
    Drivers/VL53L0X/platform/src/vl53l0x_platform_log.c
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    Drivers/VL53L0X/platform/inc
    Drivers/VL53L0X/core/inc
)


# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)

# Dodaj flagi kompilatora dla obsługi FPU
target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
)

# Dodaj flagi linkera dla obsługi FPU
target_link_options(${CMAKE_PROJECT_NAME} PRIVATE
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
)
