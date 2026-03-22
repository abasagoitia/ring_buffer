include(FetchContent)

FetchContent_Declare(unity
    GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
    GIT_TAG v2.6.1
    EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(unity)

add_executable(test_rb_init test_ring_buffer_init.c)
target_link_libraries(test_rb_init PRIVATE ring_buffer unity)
add_test(NAME test_ring_buffer_init COMMAND test_rb_init)

add_executable(test_rb_free test_ring_buffer_free.c)
target_link_libraries(test_rb_free PRIVATE ring_buffer unity)
add_test(NAME test_ring_buffer_free COMMAND test_rb_free)

add_executable(test_rb_push test_ring_buffer_push.c)
target_link_libraries(test_rb_push PRIVATE ring_buffer unity)
add_test(NAME test_ring_buffer_push COMMAND test_rb_push)

add_executable(test_rb_pop test_ring_buffer_pop.c)
target_link_libraries(test_rb_pop PRIVATE ring_buffer unity)
add_test(NAME test_ring_buffer_pop COMMAND test_rb_pop)

add_executable(test_rb_peek test_ring_buffer_peek.c)
target_link_libraries(test_rb_peek PRIVATE ring_buffer unity)
add_test(NAME test_ring_buffer_peek COMMAND test_rb_peek)

add_executable(test_rb_clear test_ring_buffer_clear.c)
target_link_libraries(test_rb_clear PRIVATE ring_buffer unity)
add_test(NAME test_ring_buffer_clear COMMAND test_rb_clear)

add_executable(test_rb_resize test_ring_buffer_resize.c)
target_link_libraries(test_rb_resize PRIVATE ring_buffer unity)
add_test(NAME test_ring_buffer_resize COMMAND test_rb_resize)