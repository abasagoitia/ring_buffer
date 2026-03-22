
if (BUILD_SHARED_LIBS)
    add_library(ring_buffer SHARED ring_buffer.c)
else ()
    add_library(ring_buffer STATIC ring_buffer.c)
endif ()

target_include_directories(ring_buffer PUBLIC ${PROJECT_SOURCE_DIR}/include/)
target_link_libraries(ring_buffer PRIVATE debugging)
target_compile_definitions(ring_buffer PRIVATE "DEBUG_LEVEL=${RING_BUFFER_LOG_LEVEL}")

if (ENABLE_RING_BUFFER_INSTALL)
    install(TARGETS ring_buffer
            EXPORT ringBufferTargets
            LIBRARY DESTINATION lib
            ARCHIVE DESTINATION lib
            RUNTIME DESTINATION bin
            INCLUDES DESTINATION include)

    install(EXPORT ringBufferTargets
            FILE ringBufferTargets.cmake
            NAMESPACE ringBuffer::
            DESTINATION lib/cmake/ringBuffer)
endif ()