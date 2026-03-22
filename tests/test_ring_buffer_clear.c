#include "unity.h"
#include "ring_buffer.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

// Define test data
#define TEST_CAPACITY 10
#define TEST_ELEMENT_SIZE sizeof(int)

// Test setup and teardown
void setUp(void) {
    // Setup will be done in each test
}

void tearDown(void) {
    // Cleanup will be done in each test
}

// Test the function with a NULL buffer
void test_ring_buffer_clear_null_buffer(void) {
    rb_status_t result = ring_buffer_clear(NULL);

    // Should return error status for NULL input
    TEST_ASSERT_EQUAL(rb_bad_args, result);
}

// Test clearing an empty buffer
void test_ring_buffer_clear_empty_buffer(void) {
    // Initialize a new ring buffer
    ring_buffer_t *buffer = ring_buffer_init(TEST_CAPACITY, TEST_ELEMENT_SIZE);
    TEST_ASSERT_NOT_NULL(buffer);

    // Verify buffer is initially empty
    TEST_ASSERT_TRUE(ring_buffer_is_empty(buffer));

    // Clear the buffer
    rb_status_t result = ring_buffer_clear(buffer);

    // Check return value
    TEST_ASSERT_EQUAL(rb_ok, result);

    // Buffer should still be empty
    TEST_ASSERT_TRUE(ring_buffer_is_empty(buffer));

    // Clean up
    ring_buffer_free(buffer);
}

// Test clearing a buffer with data
void test_ring_buffer_clear_with_data(void) {
    // Initialize a new ring buffer
    ring_buffer_t *buffer = ring_buffer_init(TEST_CAPACITY, TEST_ELEMENT_SIZE);
    TEST_ASSERT_NOT_NULL(buffer);

    // Add some data to the buffer
    for (int i = 0; i < 5; i++) {
        rb_status_t push_result = ring_buffer_push(buffer, &i);
        TEST_ASSERT_EQUAL(rb_ok, push_result);
    }

    // Verify buffer is not empty
    TEST_ASSERT_FALSE(ring_buffer_is_empty(buffer));

    // Clear the buffer
    rb_status_t result = ring_buffer_clear(buffer);

    // Check return value
    TEST_ASSERT_EQUAL(rb_ok, result);

    // Buffer should now be empty
    TEST_ASSERT_TRUE(ring_buffer_is_empty(buffer));

    // Try to pop from the cleared buffer - should fail or return empty status
    int value;
    rb_status_t pop_result = ring_buffer_pop(buffer, &value);
    TEST_ASSERT_NOT_EQUAL(rb_ok, pop_result);

    // Clean up
    ring_buffer_free(buffer);
}

// Test clearing a full buffer
void test_ring_buffer_clear_full_buffer(void) {
    // Initialize a new ring buffer
    ring_buffer_t *buffer = ring_buffer_init(TEST_CAPACITY, TEST_ELEMENT_SIZE);
    TEST_ASSERT_NOT_NULL(buffer);

    // Fill the buffer completely
    for (int i = 0; i < TEST_CAPACITY; i++) {
        rb_status_t push_result = ring_buffer_push(buffer, &i);
        TEST_ASSERT_EQUAL(rb_ok, push_result);
    }

    // Verify buffer is full
    TEST_ASSERT_TRUE(ring_buffer_is_full(buffer));

    // Clear the buffer
    rb_status_t result = ring_buffer_clear(buffer);

    // Check return value
    TEST_ASSERT_EQUAL(rb_ok, result);

    // Buffer should now be empty and not full
    TEST_ASSERT_TRUE(ring_buffer_is_empty(buffer));
    TEST_ASSERT_FALSE(ring_buffer_is_full(buffer));

    // After clearing, we should be able to add elements again
    int new_value = 42;
    rb_status_t push_result = ring_buffer_push(buffer, &new_value);
    TEST_ASSERT_EQUAL(rb_ok, push_result);

    // Verify we can peek at the value we just added
    int peek_value;
    rb_status_t peek_result = ring_buffer_peek(buffer, &peek_value);
    TEST_ASSERT_EQUAL(rb_ok, peek_result);
    TEST_ASSERT_EQUAL(new_value, peek_value);

    // Clean up
    ring_buffer_free(buffer);
}

// Run all tests
int main(void) {
    UNITY_BEGIN();

    RUN_TEST(test_ring_buffer_clear_null_buffer);
    RUN_TEST(test_ring_buffer_clear_empty_buffer);
    RUN_TEST(test_ring_buffer_clear_with_data);
    RUN_TEST(test_ring_buffer_clear_full_buffer);

    return UNITY_END();
}