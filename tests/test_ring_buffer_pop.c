#include "unity.h"
#include "ring_buffer.h"
#include <string.h>
#include <stdint.h>

// Mocks and test structures
typedef struct {
    int value;
} test_element_t;

ring_buffer_t *ring_buffer;
test_element_t test_elements[5] = {{1}, {2}, {3}, {4}, {5}};

void setUp(void) {
    // Create a new ring buffer before each test
    ring_buffer = ring_buffer_init(5, sizeof(test_element_t));
    TEST_ASSERT_NOT_NULL(ring_buffer);
}

void tearDown(void) {
    // Clean up after each test
    if (ring_buffer != NULL) {
        ring_buffer_free(ring_buffer);
        ring_buffer = NULL;
    }
}

// Test case: Null parameters should return rb_bad_args
void test_ring_buffer_pop_null_parameters(void) {
    test_element_t element;
    
    // Test null ring buffer
    rb_status_t status = ring_buffer_pop(NULL, &element);
    TEST_ASSERT_EQUAL(rb_bad_args, status);
    
    // Test null element
    status = ring_buffer_pop(ring_buffer, NULL);
    TEST_ASSERT_EQUAL(rb_bad_args, status);
    
    // Create invalid ring buffer with NULL buffer
    ring_buffer_t invalid_ring_buffer = *ring_buffer;
    invalid_ring_buffer.buffer = NULL;
    
    // Test null buffer in ring buffer structure
    status = ring_buffer_pop(&invalid_ring_buffer, &element);
    TEST_ASSERT_EQUAL(rb_bad_args, status);
}

// Test case: Popping from an empty buffer should return rb_empty
void test_ring_buffer_pop_empty_buffer(void) {
    test_element_t element;
    
    // Buffer is empty by default after creation
    rb_status_t status = ring_buffer_pop(ring_buffer, &element);
    TEST_ASSERT_EQUAL(rb_empty, status);
}

// Test case: Popping a single element from buffer
void test_ring_buffer_pop_single_element(void) {
    test_element_t element;
    
    // Push an element
    TEST_ASSERT_EQUAL(rb_ok, ring_buffer_push(ring_buffer, &test_elements[0]));
    
    // Pop the element
    rb_status_t status = ring_buffer_pop(ring_buffer, &element);
    TEST_ASSERT_EQUAL(rb_ok, status);
    TEST_ASSERT_EQUAL(test_elements[0].value, element.value);
    
    // Buffer should be empty now
    TEST_ASSERT_TRUE(ring_buffer_is_empty(ring_buffer));
    TEST_ASSERT_EQUAL(0, ring_buffer->count);
}

// Test case: Popping multiple elements (FIFO behavior)
void test_ring_buffer_pop_multiple_elements(void) {
    test_element_t element;
    
    // Push multiple elements
    for (int i = 0; i < 3; i++) {
        TEST_ASSERT_EQUAL(rb_ok, ring_buffer_push(ring_buffer, &test_elements[i]));
    }
    
    // Pop and verify each element comes out in FIFO order
    for (int i = 0; i < 3; i++) {
        rb_status_t status = ring_buffer_pop(ring_buffer, &element);
        TEST_ASSERT_EQUAL(rb_ok, status);
        TEST_ASSERT_EQUAL(test_elements[i].value, element.value);
    }
    
    // Buffer should be empty now
    TEST_ASSERT_TRUE(ring_buffer_is_empty(ring_buffer));
}

// Test case: Verify head wrapping around the buffer
void test_ring_buffer_pop_wrap_around(void) {
    test_element_t element;
    
    // Fill the buffer
    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_EQUAL(rb_ok, ring_buffer_push(ring_buffer, &test_elements[i]));
    }
    
    // The buffer should be full
    TEST_ASSERT_TRUE(ring_buffer->full);
    
    // Pop two elements to make room
    for (int i = 0; i < 2; i++) {
        TEST_ASSERT_EQUAL(rb_ok, ring_buffer_pop(ring_buffer, &element));
    }
    
    // Push two more elements to force wraparound
    TEST_ASSERT_EQUAL(rb_ok, ring_buffer_push(ring_buffer, &test_elements[0]));
    TEST_ASSERT_EQUAL(rb_ok, ring_buffer_push(ring_buffer, &test_elements[1]));
    
    // Now pop all elements and verify order
    // Should get: [2, 3, 4, 0, 1] (index values)
    int expected_values[] = {3, 4, 5, 1, 2};
    
    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_EQUAL(rb_ok, ring_buffer_pop(ring_buffer, &element));
        TEST_ASSERT_EQUAL(expected_values[i], element.value);
    }
    
    // Buffer should be empty
    TEST_ASSERT_TRUE(ring_buffer_is_empty(ring_buffer));
}

// Test case: Verify 'full' flag is cleared after pop
void test_ring_buffer_pop_clear_full_flag(void) {
    test_element_t element;
    
    // Fill the buffer to make it full
    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_EQUAL(rb_ok, ring_buffer_push(ring_buffer, &test_elements[i]));
    }
    
    // Verify buffer is full
    TEST_ASSERT_TRUE(ring_buffer->full);
    
    // Pop one element
    TEST_ASSERT_EQUAL(rb_ok, ring_buffer_pop(ring_buffer, &element));
    
    // Verify full flag is cleared
    TEST_ASSERT_FALSE(ring_buffer->full);
}

// Main function to run all tests
int main(void) {
    UNITY_BEGIN();
    
    RUN_TEST(test_ring_buffer_pop_null_parameters);
    RUN_TEST(test_ring_buffer_pop_empty_buffer);
    RUN_TEST(test_ring_buffer_pop_single_element);
    RUN_TEST(test_ring_buffer_pop_multiple_elements);
    RUN_TEST(test_ring_buffer_pop_wrap_around);
    RUN_TEST(test_ring_buffer_pop_clear_full_flag);
    
    return UNITY_END();
}