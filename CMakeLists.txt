cmake_minimum_required(VERSION 3.30)
project(ring_buffer
        VERSION 1.0.0
        LANGUAGES C
)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/lib)

option("ENABLE_RING_BUFFER_TESTS" "Enables or disables building of tests" OFF)
option("RING_BUFFER_LOG_LEVEL" "Sets the log level of the project when built in debug mode" "DBG")
option("BUILD_SHARED_LIBS" "Enables or disables dynamic/static linking" OFF)

add_subdirectory(${PROJECT_SOURCE_DIR}/deps)
add_subdirectory(${PROJECT_SOURCE_DIR}/src)
add_subdirectory(${PROJECT_SOURCE_DIR}/include)

if (ENABLE_RING_BUFFER_TESTS)
    enable_testing()
    add_subdirectory(${PROJECT_SOURCE_DIR}/tests)
endif ()