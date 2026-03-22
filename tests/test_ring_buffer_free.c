//
// Created by everythingnice on 5/10/25.
//

#include "ring_buffer.h"
#include <stdlib.h>
#include <unity.h>

ring_buffer_t *ring_buffer = NULL;

void setUp(void) {
    ring_buffer = ring_buffer_init(10, 10);
    TEST_ASSERT_NOT_NULL(ring_buffer);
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

void test_free_valid(void) {
    rb_status_t status = ring_buffer_free(ring_buffer);
    ring_buffer = NULL;
    TEST_ASSERT_EQUAL(rb_ok, status);
}

void test_free_null(void) {
    rb_status_t status = ring_buffer_free(NULL);
    TEST_ASSERT_EQUAL(rb_bad_args, status);
}


int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_free_valid);
    RUN_TEST(test_free_null);
    return UNITY_END();
}