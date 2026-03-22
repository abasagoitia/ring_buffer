#include "unity.h"
#include "ring_buffer.h"
#include <string.h>

// Test variables
ring_buffer_t *test_buffer;
int test_data[5] = {10, 20, 30, 40, 50};
int output_data;

void setUp(void) {
    // Initialize a test buffer before each test
    test_buffer = ring_buffer_init(5, sizeof(int));
    TEST_ASSERT_NOT_NULL(test_buffer);

    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_EQUAL(rb_ok, ring_buffer_push(test_buffer, &test_data[i]));

    }

    output_data = 0;
}

void tearDown(void) {
    if (NULL != test_buffer) {
        ring_buffer_free(test_buffer);
        test_buffer = NULL;
    }
}

// Test case: Passing NULL as the ring buffer
void test_RingBufferPeek_NullBuffer(void) {
    rb_status_t result = ring_buffer_peek(NULL, &output_data);
    TEST_ASSERT_EQUAL(rb_bad_args, result);
    TEST_ASSERT_EQUAL(0, output_data); // Output should remain unchanged
}

// Test case: Passing a ring buffer with NULL buffer
void test_RingBufferPeek_NullBufferPointer(void) {
    ring_buffer_t null_buffer = {0};
    null_buffer.element_size = sizeof(int);

    rb_status_t result = ring_buffer_peek(&null_buffer, &output_data);
    TEST_ASSERT_EQUAL(rb_bad_args, result);
    TEST_ASSERT_EQUAL(0, output_data); // Output should remain unchanged
}

// Test case: Passing NULL as the output element
void test_RingBufferPeek_NullElement(void) {
    rb_status_t result = ring_buffer_peek(test_buffer, NULL);
    TEST_ASSERT_EQUAL(rb_bad_args, result);
}

// Test case: Peek from an empty buffer
void test_RingBufferPeek_EmptyBuffer(void) {
    test_buffer->count = 0; // Make the buffer empty

    rb_status_t result = ring_buffer_peek(test_buffer, &output_data);
    TEST_ASSERT_EQUAL(rb_empty, result);
    TEST_ASSERT_EQUAL(0, output_data); // Output should remain unchanged
}

// Test case: Successfully peek the head element
void test_RingBufferPeek_Success(void) {
    rb_status_t result = ring_buffer_peek(test_buffer, &output_data);

    TEST_ASSERT_EQUAL(rb_ok, result);
    TEST_ASSERT_EQUAL(10, output_data); // Should get the element at head (index 0)
}

// Test case: Peek with head not at the beginning
void test_RingBufferPeek_HeadNotAtBeginning(void) {
    test_buffer->head = 2; // Head is at index 2

    rb_status_t result = ring_buffer_peek(test_buffer, &output_data);

    TEST_ASSERT_EQUAL(rb_ok, result);
    TEST_ASSERT_EQUAL(30, output_data); // Should get the element at head (index 2)
}

// Test case: Verify that peek doesn't modify the buffer state
void test_RingBufferPeek_DoesNotModifyBuffer(void) {
    size_t original_count = test_buffer->count;
    size_t original_head = test_buffer->head;
    size_t original_tail = test_buffer->tail;

    ring_buffer_peek(test_buffer, &output_data);

    // Buffer state should remain unchanged
    TEST_ASSERT_EQUAL(original_count, test_buffer->count);
    TEST_ASSERT_EQUAL(original_head, test_buffer->head);
    TEST_ASSERT_EQUAL(original_tail, test_buffer->tail);
}

// Test case: Peeking with non-integer data type
void test_RingBufferPeek_NonIntegerType(void) {
    // Setup buffer with char data
    char char_data[5] = {'a', 'b', 'c', 'd', 'e'};
    char output_char = '\0';

    ring_buffer_t char_buffer = {0};
    char_buffer.buffer = char_data;
    char_buffer.element_size = sizeof(char);
    char_buffer.capacity = 5;
    char_buffer.count = 3;
    char_buffer.head = 0;
    char_buffer.tail = 3;

    rb_status_t result = ring_buffer_peek(&char_buffer, &output_char);

    TEST_ASSERT_EQUAL(rb_ok, result);
    TEST_ASSERT_EQUAL('a', output_char);
}

// Main test runner
int main(void) {
    UNITY_BEGIN();

    RUN_TEST(test_RingBufferPeek_NullBuffer);
    RUN_TEST(test_RingBufferPeek_NullBufferPointer);
    RUN_TEST(test_RingBufferPeek_NullElement);
    RUN_TEST(test_RingBufferPeek_EmptyBuffer);
    RUN_TEST(test_RingBufferPeek_Success);
    RUN_TEST(test_RingBufferPeek_HeadNotAtBeginning);
    RUN_TEST(test_RingBufferPeek_DoesNotModifyBuffer);
    RUN_TEST(test_RingBufferPeek_NonIntegerType);

    return UNITY_END();
}