cmake_minimum_required(VERSION 3.22.1)
project(NitroMmkv LANGUAGES C CXX)

set (PACKAGE_NAME NitroMmkv)

# Find all C++ files (shared and platform specifics)
file(GLOB_RECURSE shared_files CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/../cpp/*.cpp"
)
file(GLOB_RECURSE android_files CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/src/main/cpp/*.cpp"
)

# Define C++ library and add all sources
add_library(${PACKAGE_NAME} SHARED
            ${shared_files}
            ${android_files}
)
target_compile_features(${PACKAGE_NAME} PUBLIC cxx_std_20)

# Optionally configure MMKV log level (passed from Gradle as -DMMKV_LOG_LEVEL=<0-4>)
if(DEFINED MMKV_LOG_LEVEL)
  target_compile_definitions(${PACKAGE_NAME} PRIVATE MMKV_LOG_LEVEL=${MMKV_LOG_LEVEL})
endif()

# Find MMKV prefab package (from the io.github.zhongwuzw:mmkv gradle dependency)
find_package(mmkv REQUIRED CONFIG)

# Add Nitrogen specs :)
include(${CMAKE_CURRENT_SOURCE_DIR}/../nitrogen/generated/android/NitroMmkv+autolinking.cmake)

# Set up local includes
target_include_directories(${PACKAGE_NAME} PRIVATE
        "src/main/cpp"
        "../cpp"
)

find_library(LOG_LIB log)

# Link all libraries together
target_link_libraries(
        ${PACKAGE_NAME}
        ${LOG_LIB}
        mmkv::mmkv                  # <-- MMKV core
        android                     # <-- Android core
)
