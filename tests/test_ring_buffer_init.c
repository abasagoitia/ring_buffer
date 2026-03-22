//
// Created by everythingnice on 5/10/25.
//

#include "ring_buffer.h"
#include <stdlib.h>
#include <unity.h>

ring_buffer_t *ring_buffer = NULL;

void setUp(void) {

}

void tearDown(void) {
    if (NULL != ring_buffer) {
        if (NULL != ring_buffer->buffer) {
            free(ring_buffer->buffer);
        }
        free(ring_buffer);
        ring_buffer = NULL;
    }
}

void test_init_zero_capacity(void) {
    ring_buffer = ring_buffer_init(0, 10);
    TEST_ASSERT_NULL(ring_buffer);
}

void test_init_zero_element_size(void) {
    ring_buffer = ring_buffer_init(10, 0);
}

void test_init_zero_both(void) {
    ring_buffer = ring_buffer_init(0, 0);
    TEST_ASSERT_NULL(ring_buffer);
}

void test_init_valid(void) {
    ring_buffer = ring_buffer_init(10, 10);
    TEST_ASSERT_NOT_NULL(ring_buffer);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_init_zero_capacity);
    RUN_TEST(test_init_zero_element_size);
    RUN_TEST(test_init_zero_both);
    RUN_TEST(test_init_valid);
    return UNITY_END();
}