#include "ring_buffer.h"
#include "unity.h"
#include <stdlib.h>
#include <string.h>

// Setup and teardown functions
void setUp(void) {
    // Setup code if needed
}

void tearDown(void) {
    // Teardown code if needed
}

// Test cases for ring_buffer_resize

void test_ring_buffer_resize_null_buffer(void) {
    // Test that function handles NULL buffer correctly
    rb_status_t status = ring_buffer_resize(NULL, 10);
    TEST_ASSERT_EQUAL(rb_bad_args, status);
}

void test_ring_buffer_resize_zero_capacity(void) {
    // Test that function rejects zero capacity
    ring_buffer_t *rb = ring_buffer_init(5, sizeof(int));
    TEST_ASSERT_NOT_NULL(rb);

    rb_status_t status = ring_buffer_resize(rb, 0);
    TEST_ASSERT_EQUAL(rb_bad_args, status);

    // Ensure buffer was not changed
    TEST_ASSERT_EQUAL(5, rb->capacity);

    ring_buffer_free(rb);
}

void test_ring_buffer_resize_smaller_capacity(void) {
    // Test that function rejects smaller capacity than current
    ring_buffer_t *rb = ring_buffer_init(10, sizeof(int));
    TEST_ASSERT_NOT_NULL(rb);

    rb_status_t status = ring_buffer_resize(rb, 5);
    TEST_ASSERT_EQUAL(rb_bad_args, status);

    // Ensure buffer was not changed
    TEST_ASSERT_EQUAL(10, rb->capacity);

    ring_buffer_free(rb);
}

void test_ring_buffer_resize_empty_buffer(void) {
    // Test resizing an empty buffer
    ring_buffer_t *rb = ring_buffer_init(5, sizeof(int));
    TEST_ASSERT_NOT_NULL(rb);

    // Verify the buffer is empty
    TEST_ASSERT_TRUE(ring_buffer_is_empty(rb));

    rb_status_t status = ring_buffer_resize(rb, 10);
    TEST_ASSERT_EQUAL(rb_ok, status);

    // Verify resized buffer properties
    TEST_ASSERT_EQUAL(10, rb->capacity);
    TEST_ASSERT_EQUAL(0, rb->head);
    TEST_ASSERT_EQUAL(0, rb->tail);
    TEST_ASSERT_EQUAL(0, rb->count);
    TEST_ASSERT_FALSE(rb->full);
    TEST_ASSERT_TRUE(ring_buffer_is_empty(rb));

    ring_buffer_free(rb);
}

void test_ring_buffer_resize_partially_filled_buffer(void) {
    // Test resizing a partially filled buffer
    ring_buffer_t *rb = ring_buffer_init(5, sizeof(int));
    TEST_ASSERT_NOT_NULL(rb);

    // Fill with 3 integers (1,2,3)
    for (int i = 1; i <= 3; i++) {
        rb_status_t push_status = ring_buffer_push(rb, &i);
        TEST_ASSERT_EQUAL(rb_ok, push_status);
    }

    rb_status_t status = ring_buffer_resize(rb, 10);
    TEST_ASSERT_EQUAL(rb_ok, status);

    // Verify resized buffer properties
    TEST_ASSERT_EQUAL(10, rb->capacity);
    TEST_ASSERT_EQUAL(0, rb->head);
    TEST_ASSERT_EQUAL(3, rb->tail);
    TEST_ASSERT_EQUAL(3, rb->count);
    TEST_ASSERT_FALSE(rb->full);

    // Verify data integrity after resize by popping and checking values
    for (int i = 1; i <= 3; i++) {
        int         value;
        rb_status_t pop_status = ring_buffer_pop(rb, &value);
        TEST_ASSERT_EQUAL(rb_ok, pop_status);
        TEST_ASSERT_EQUAL(i, value);
    }

    // Buffer should now be empty
    TEST_ASSERT_TRUE(ring_buffer_is_empty(rb));

    ring_buffer_free(rb);
}

void test_ring_buffer_resize_full_buffer(void) {
    // Test resizing a full buffer
    ring_buffer_t *rb = ring_buffer_init(5, sizeof(int));
    TEST_ASSERT_NOT_NULL(rb);

    // Fill the buffer completely
    for (int i = 1; i <= 5; i++) {
        rb_status_t push_status = ring_buffer_push(rb, &i);
        TEST_ASSERT_EQUAL(rb_ok, push_status);
    }

    // Verify the buffer is full
    TEST_ASSERT_TRUE(ring_buffer_is_full(rb));

    rb_status_t status = ring_buffer_resize(rb, 10);
    TEST_ASSERT_EQUAL(rb_ok, status);

    // Verify resized buffer properties
    TEST_ASSERT_EQUAL(10, rb->capacity);
    TEST_ASSERT_EQUAL(0, rb->head);
    TEST_ASSERT_EQUAL(5, rb->tail);
    TEST_ASSERT_EQUAL(5, rb->count);
    TEST_ASSERT_FALSE(rb->full);

    // Verify data integrity after resize by popping and checking values
    for (int i = 1; i <= 5; i++) {
        int         value;
        rb_status_t pop_status = ring_buffer_pop(rb, &value);
        TEST_ASSERT_EQUAL(rb_ok, pop_status);
        TEST_ASSERT_EQUAL(i, value);
    }

    // Buffer should now be empty
    TEST_ASSERT_TRUE(ring_buffer_is_empty(rb));

    ring_buffer_free(rb);
}

void test_ring_buffer_resize_wrapped_buffer(void) {
    // Test resizing a buffer with wrapped data
    ring_buffer_t *rb = ring_buffer_init(5, sizeof(int));
    TEST_ASSERT_NOT_NULL(rb);

    // Fill the buffer completely
    for (int i = 1; i <= 5; i++) {
        rb_status_t push_status = ring_buffer_push(rb, &i);
        TEST_ASSERT_EQUAL(rb_ok, push_status);
    }

    // Pop 2 items to create space at the beginning
    int         discard;
    rb_status_t pop_status = ring_buffer_pop(rb, &discard);
    TEST_ASSERT_EQUAL(rb_ok, pop_status);
    pop_status = ring_buffer_pop(rb, &discard);
    TEST_ASSERT_EQUAL(rb_ok, pop_status);

    // Push 2 new items to wrap around
    int         val6 = 6, val7 = 7;
    rb_status_t push_status = ring_buffer_push(rb, &val6);
    TEST_ASSERT_EQUAL(rb_ok, push_status);
    push_status = ring_buffer_push(rb, &val7);
    TEST_ASSERT_EQUAL(rb_ok, push_status);

    // Buffer should now have [6, 7, 3, 4, 5] with head at index 2

    rb_status_t status = ring_buffer_resize(rb, 10);
    TEST_ASSERT_EQUAL(rb_ok, status);

    // Verify resized buffer properties
    TEST_ASSERT_EQUAL(10, rb->capacity);
    TEST_ASSERT_EQUAL(0, rb->head);
    TEST_ASSERT_EQUAL(5, rb->tail);
    TEST_ASSERT_EQUAL(5, rb->count);
    TEST_ASSERT_FALSE(rb->full);

    // Verify data integrity after resize by popping and checking values
    int expected[5] = {3, 4, 5, 6, 7};
    for (int i = 0; i < 5; i++) {
        int         value;
        rb_status_t pop_status = ring_buffer_pop(rb, &value);
        TEST_ASSERT_EQUAL(rb_ok, pop_status);
        TEST_ASSERT_EQUAL(expected[i], value);
    }

    // Buffer should now be empty
    TEST_ASSERT_TRUE(ring_buffer_is_empty(rb));

    ring_buffer_free(rb);
}

void test_ring_buffer_resize_to_exact_count(void) {
    // Test when new capacity exactly equals count (should not be full)
    ring_buffer_t *rb = ring_buffer_init(10, sizeof(int));
    TEST_ASSERT_NOT_NULL(rb);

    // Fill with 3 integers
    for (int i = 1; i <= 3; i++) {
        rb_status_t push_status = ring_buffer_push(rb, &i);
        TEST_ASSERT_EQUAL(rb_ok, push_status);
    }

    rb_status_t status = ring_buffer_resize(rb, 3);
    TEST_ASSERT_EQUAL(rb_bad_args, status);    // Should fail as new capacity < current capacity

    // Create a new buffer with capacity 2
    ring_buffer_free(rb);
    rb = ring_buffer_init(2, sizeof(int));
    TEST_ASSERT_NOT_NULL(rb);

    // Fill with 2 integers
    for (int i = 1; i <= 2; i++) {
        rb_status_t push_status = ring_buffer_push(rb, &i);
        TEST_ASSERT_EQUAL(rb_ok, push_status);
    }

    // Verify buffer is full
    TEST_ASSERT_TRUE(ring_buffer_is_full(rb));

    status = ring_buffer_resize(rb, 3);
    TEST_ASSERT_EQUAL(rb_ok, status);

    // Verify buffer is no longer full after resize
    TEST_ASSERT_EQUAL(3, rb->capacity);
    TEST_ASSERT_EQUAL(2, rb->count);
    TEST_ASSERT_EQUAL(0, rb->head);
    TEST_ASSERT_EQUAL(2, rb->tail);
    TEST_ASSERT_FALSE(rb->full);
    TEST_ASSERT_FALSE(ring_buffer_is_full(rb));

    // Add one more item to reach capacity
    int         val3        = 3;
    rb_status_t push_status = ring_buffer_push(rb, &val3);
    TEST_ASSERT_EQUAL(rb_ok, push_status);
    TEST_ASSERT_TRUE(ring_buffer_is_full(rb));

    ring_buffer_free(rb);
}

void test_ring_buffer_resize_and_verify_tail_wrapping(void) {
    // Test that tail properly wraps around in the new capacity
    ring_buffer_t *rb = ring_buffer_init(5, sizeof(int));
    TEST_ASSERT_NOT_NULL(rb);

    // Add 3 items
    for (int i = 1; i <= 3; i++) {
        rb_status_t push_status = ring_buffer_push(rb, &i);
        TEST_ASSERT_EQUAL(rb_ok, push_status);
    }

    // Resize to 10
    rb_status_t status = ring_buffer_resize(rb, 10);
    TEST_ASSERT_EQUAL(rb_ok, status);

    // Add items until we wrap around in the new capacity
    for (int i = 4; i <= 10; i++) {
        rb_status_t push_status = ring_buffer_push(rb, &i);
        TEST_ASSERT_EQUAL(rb_ok, push_status);
    }

    // We should have 12 items (3 initial + 9 added) with tail at index 2
    TEST_ASSERT_EQUAL(10, rb->capacity);
    TEST_ASSERT_EQUAL(10, rb->count);
    TEST_ASSERT_TRUE(ring_buffer_is_full(rb));

    // Pop all items and check values
    for (int i = 1; i <= 10; i++) {
        int         value;
        rb_status_t pop_status = ring_buffer_pop(rb, &value);
        TEST_ASSERT_EQUAL(rb_ok, pop_status);
        TEST_ASSERT_EQUAL(i, value);
    }

    TEST_ASSERT_TRUE(ring_buffer_is_empty(rb));
    ring_buffer_free(rb);
}

int main(void) {
    UNITY_BEGIN();

    // Parameter validation tests
    RUN_TEST(test_ring_buffer_resize_null_buffer);
    RUN_TEST(test_ring_buffer_resize_zero_capacity);
    RUN_TEST(test_ring_buffer_resize_smaller_capacity);

    // Functionality tests
    RUN_TEST(test_ring_buffer_resize_empty_buffer);
    RUN_TEST(test_ring_buffer_resize_partially_filled_buffer);
    RUN_TEST(test_ring_buffer_resize_full_buffer);
    RUN_TEST(test_ring_buffer_resize_wrapped_buffer);
    RUN_TEST(test_ring_buffer_resize_to_exact_count);
    RUN_TEST(test_ring_buffer_resize_and_verify_tail_wrapping);

    return UNITY_END();
}
