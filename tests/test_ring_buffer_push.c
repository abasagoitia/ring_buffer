#include "unity.h"
#include "ring_buffer.h"
#include <stdlib.h>
#include <string.h>

ring_buffer_t *ring_buff = NULL;
int test_data = 0;
char *test_str = NULL;

void setUp(void) {
    ring_buff = ring_buffer_init(5, sizeof(int));
    TEST_ASSERT_NOT_NULL(ring_buff);

    test_data = 42;
    test_str = "test";
}

void tearDown(void) {
    if (ring_buff != NULL) {
        ring_buffer_free(ring_buff);
        ring_buff = NULL;
    }
}

void test_ring_buffer_push_null_buffer(void) {
    // Test pushing to NULL buffer
    rb_status_t status = ring_buffer_push(NULL, &test_data);
    TEST_ASSERT_EQUAL(rb_bad_args, status);
}

void test_ring_buffer_push_null_element(void) {
    // Test pushing NULL element
    rb_status_t status = ring_buffer_push(ring_buff, NULL);
    TEST_ASSERT_EQUAL(rb_bad_args, status);
}

void test_ring_buffer_push_null_internal_buffer(void) {
    // Test when internal buffer is NULL
    free(ring_buff->buffer);
    ring_buff->buffer = NULL;

    rb_status_t status = ring_buffer_push(ring_buff, &test_data);
    TEST_ASSERT_EQUAL(rb_bad_args, status);
}

void test_ring_buffer_push_to_empty_buffer(void) {
    // Test pushing to an empty buffer
    rb_status_t status = ring_buffer_push(ring_buff, &test_data);

    TEST_ASSERT_EQUAL(rb_ok, status);
    TEST_ASSERT_EQUAL(1, ring_buff->count);
    TEST_ASSERT_EQUAL(0, ring_buff->head);
    TEST_ASSERT_EQUAL(1, ring_buff->tail);
    TEST_ASSERT_FALSE(ring_buff->full);

    // Verify the element was actually copied
    int *stored_data = (int*)ring_buff->buffer;
    TEST_ASSERT_EQUAL(test_data, stored_data[0]);
}

void test_ring_buffer_push_multiple_elements(void) {
    // Test pushing multiple elements
    int values[] = {10, 20, 30, 40};
    rb_status_t status;

    for (int i = 0; i < 4; i++) {
        status = ring_buffer_push(ring_buff, &values[i]);
        TEST_ASSERT_EQUAL(rb_ok, status);
    }

    TEST_ASSERT_EQUAL(4, ring_buff->count);
    TEST_ASSERT_EQUAL(0, ring_buff->head);
    TEST_ASSERT_EQUAL(4, ring_buff->tail);
    TEST_ASSERT_FALSE(ring_buff->full);

    // Verify all elements were correctly stored
    int *stored_data = (int*)ring_buff->buffer;
    for (int i = 0; i < 4; i++) {
        TEST_ASSERT_EQUAL(values[i], stored_data[i]);
    }
}

void test_ring_buffer_push_until_full(void) {
    // Test pushing until buffer is full (5 elements)
    int values[] = {10, 20, 30, 40, 50};
    rb_status_t status;

    for (int i = 0; i < 5; i++) {
        status = ring_buffer_push(ring_buff, &values[i]);
        TEST_ASSERT_EQUAL(rb_ok, status);
    }

    TEST_ASSERT_EQUAL(5, ring_buff->count);
    TEST_ASSERT_EQUAL(0, ring_buff->head);
    TEST_ASSERT_EQUAL(0, ring_buff->tail);  // Wrapped around to 0
    TEST_ASSERT_TRUE(ring_buff->full);

    // Verify all elements were correctly stored
    int *stored_data = (int*)ring_buff->buffer;
    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_EQUAL(values[i], stored_data[i]);
    }
}

void test_ring_buffer_push_when_full(void) {
    // Fill the buffer first
    int values[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) {
        ring_buffer_push(ring_buff, &values[i]);
    }

    // Now buffer should be full
    TEST_ASSERT_TRUE(ring_buff->full);

    // Try to push once more
    int extra_value = 60;
    rb_status_t status = ring_buffer_push(ring_buff, &extra_value);

    // Should report full status
    TEST_ASSERT_EQUAL(rb_full, status);

    // Count and other properties should remain unchanged
    TEST_ASSERT_EQUAL(5, ring_buff->count);
    TEST_ASSERT_TRUE(ring_buff->full);
}

void test_ring_buffer_push_different_data_types(void) {
    // Create a buffer for strings (char pointers)
    free(ring_buff->buffer);
    ring_buff->element_size = sizeof(char*);
    ring_buff->buffer = malloc(ring_buff->element_size * ring_buff->capacity);
    TEST_ASSERT_NOT_NULL(ring_buff->buffer);

    char *string_value = test_str;
    rb_status_t status = ring_buffer_push(ring_buff, &string_value);

    TEST_ASSERT_EQUAL(rb_ok, status);
    TEST_ASSERT_EQUAL(1, ring_buff->count);

    // Verify the string pointer was stored correctly
    char **stored_data = (char**)ring_buff->buffer;
    TEST_ASSERT_EQUAL_STRING(test_str, *stored_data);
}

void test_ring_buffer_push_wrap_around(void) {
    // Manipulate head and tail to force a wrap-around condition
    ring_buff->head = 3;
    ring_buff->tail = 3;

    int values[] = {10, 20, 30};
    rb_status_t status;

    for (int i = 0; i < 3; i++) {
        status = ring_buffer_push(ring_buff, &values[i]);
        TEST_ASSERT_EQUAL(rb_ok, status);
    }

    TEST_ASSERT_EQUAL(3, ring_buff->count);
    TEST_ASSERT_EQUAL(3, ring_buff->head);
    TEST_ASSERT_EQUAL(1, ring_buff->tail);  // Wrapped from 3 to 0, then to 1
    TEST_ASSERT_FALSE(ring_buff->full);

    // Verify elements were stored correctly (in positions 3, 4, 0)
    int *stored_data = (int*)ring_buff->buffer;
    TEST_ASSERT_EQUAL(values[0], stored_data[3]);
    TEST_ASSERT_EQUAL(values[1], stored_data[4]);
    TEST_ASSERT_EQUAL(values[2], stored_data[0]);
}

// Main test runner
int main(void) {
    UNITY_BEGIN();

    RUN_TEST(test_ring_buffer_push_null_buffer);
    RUN_TEST(test_ring_buffer_push_null_element);
    RUN_TEST(test_ring_buffer_push_null_internal_buffer);
    RUN_TEST(test_ring_buffer_push_to_empty_buffer);
    RUN_TEST(test_ring_buffer_push_multiple_elements);
    RUN_TEST(test_ring_buffer_push_until_full);
    RUN_TEST(test_ring_buffer_push_when_full);
    RUN_TEST(test_ring_buffer_push_different_data_types);
    RUN_TEST(test_ring_buffer_push_wrap_around);
    
    return UNITY_END();
}