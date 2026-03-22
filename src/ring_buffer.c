//
// Created by everythingnice on 5/10/25.
//

#include "ring_buffer.h"
#include "debugging.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

ring_buffer_t *ring_buffer_init(uint64_t capacity, uint64_t element_size) {
    ring_buffer_t *ring_buff = NULL;
    dbg_print(DBG, "Initializing ring buffer");

    dbg_check_goto(EMERG, 0 == capacity, end, "Invalid capacity");
    dbg_check_goto(EMERG, 0 == element_size, end, "Invalid element size");

    dbg_print(DBG, "Allocating memory for ring buffer");
    ring_buff = calloc(1, sizeof(ring_buffer_t));
    dbg_check_goto(EMERG, NULL == ring_buff, end, "Failed to allocate memory for ring buffer");

    dbg_print(DBG, "Allocating memory for ring buffer buffer");
    ring_buff->buffer = calloc(capacity, element_size);
    dbg_check_goto(EMERG, NULL == ring_buff->buffer, free_rb, "Failed to allocate memory for ring buffer buffer");

    // Some of these values do not need to be set since we are using calloc.
    ring_buff->element_size = element_size;
    ring_buff->capacity     = capacity;
    ring_buff->head         = 0;
    ring_buff->tail         = 0;
    ring_buff->count        = 0;
    ring_buff->full         = false;

    dbg_print(DBG, "Initialized ring buffer");
    goto end;

free_rb:
    free(ring_buff);
    ring_buff = NULL;

end:
    return ring_buff;
}

rb_status_t ring_buffer_free(ring_buffer_t *ring_buff) {
    rb_status_t status = rb_err;
    dbg_print(DBG, "Freeing ring buffer");

    dbg_check_goto(WARN, NULL == ring_buff, bad_args, "Invalid ring buffer");
    dbg_check_goto(WARN, NULL == ring_buff->buffer, bad_args, "Invalid ring buffer buffer");

    free(ring_buff->buffer);
    memset(ring_buff, 0, sizeof(ring_buffer_t));
    status = rb_ok;
    dbg_print(DBG, "Freed ring buffer");
    goto end;

bad_args:
    dbg_print(WARN, "Invalid ring buffer");
    status = rb_bad_args;

end:
    return status;
}

bool ring_buffer_is_empty(const ring_buffer_t *ring_buff) {
    dbg_check_return(WARN, NULL == ring_buff, false, "Invalid ring buffer");
    return ring_buff->count == 0;
}

bool ring_buffer_is_full(const ring_buffer_t *ring_buff) {
    dbg_check_return(WARN, NULL == ring_buff, false, "Invalid ring buffer");
    return ring_buff->full;
}

rb_status_t ring_buffer_push(ring_buffer_t *ring_buff, const void *element) {
    rb_status_t status = rb_err;
    void       *dest   = NULL;
    dbg_print(DBG, "Pushing element to ring buffer");

    dbg_check_goto(WARN, NULL == ring_buff, invalid_args, "Invalid ring buffer");
    dbg_check_goto(WARN, NULL == ring_buff->buffer, invalid_args, "Invalid ring buffer buffer");
    dbg_check_goto(WARN, NULL == element, invalid_args, "Invalid element");

    if (true == ring_buffer_is_full(ring_buff)) {
        dbg_print(DBG, "Ring buffer is full");
        status = rb_full;
        goto end;
    }

    dest = (uint8_t *) ring_buff->buffer + (ring_buff->tail * ring_buff->element_size);
    memcpy(dest, element, ring_buff->element_size);

    ring_buff->tail = (ring_buff->tail + 1) % ring_buff->capacity;
    ring_buff->count++;

    dbg_print(DBG, "Pushed element to ring buffer");
    if (ring_buff->tail == ring_buff->head) {
        dbg_print(WARN, "Ring buffer is full");
        ring_buff->full = true;
    }

    status = rb_ok;
    goto end;

invalid_args:
    status = rb_bad_args;
end:
    return status;
}

rb_status_t ring_buffer_pop(ring_buffer_t *ring_buff, void *element) {
    rb_status_t status = rb_err;
    void       *src    = NULL;
    dbg_print(DBG, "Popping element from ring buffer");

    dbg_check_goto(WARN, NULL == ring_buff, invalid_args, "Invalid ring buffer");
    dbg_check_goto(WARN, NULL == ring_buff->buffer, invalid_args, "Invalid ring buffer buffer");
    dbg_check_goto(WARN, NULL == element, invalid_args, "Invalid element");

    if (true == ring_buffer_is_empty(ring_buff)) {
        dbg_print(DBG, "Ring buffer is empty");
        status = rb_empty;
        goto end;
    }

    src = (uint8_t *) ring_buff->buffer + (ring_buff->head * ring_buff->element_size);
    memcpy(element, src, ring_buff->element_size);

    ring_buff->head = (ring_buff->head + 1) % ring_buff->capacity;
    ring_buff->count--;
    ring_buff->full = false;

    dbg_print(DBG, "Popped element from ring buffer");
    status = rb_ok;
    goto end;

invalid_args:
    status = rb_bad_args;
end:
    return status;
}

rb_status_t ring_buffer_peek(const ring_buffer_t *ring_buff, void *element) {
    rb_status_t status = rb_err;
    void       *src    = NULL;
    dbg_print(DBG, "Peeking element from ring buffer");

    dbg_check_goto(WARN, NULL == ring_buff, invalid_args, "Invalid ring buffer");
    dbg_check_goto(WARN, NULL == ring_buff->buffer, invalid_args, "Invalid ring buffer buffer");
    dbg_check_goto(WARN, NULL == element, invalid_args, "Invalid element");

    if (true == ring_buffer_is_empty(ring_buff)) {
        dbg_print(DBG, "Ring buffer is empty");
        status = rb_empty;
        goto end;
    }

    src = (uint8_t *) ring_buff->buffer + (ring_buff->head * ring_buff->element_size);
    memcpy(element, src, ring_buff->element_size);
    dbg_print(DBG, "Peeked element from ring buffer");
    status = rb_ok;
    goto end;

invalid_args:
    status = rb_bad_args;
end:
    return status;
}

rb_status_t ring_buffer_clear(ring_buffer_t *ring_buff) {
    rb_status_t status = rb_err;
    dbg_print(DBG, "Clearing ring buffer");

    dbg_check_goto(WARN, NULL == ring_buff, invalid_args, "Invalid ring buffer");
    ring_buff->head  = 0;
    ring_buff->tail  = 0;
    ring_buff->count = 0;
    ring_buff->full  = false;

    dbg_print(DBG, "Cleared ring buffer");
    status = rb_ok;
    goto end;

invalid_args:
    status = rb_bad_args;
end:
    return status;
}

rb_status_t ring_buffer_resize(ring_buffer_t *ring_buff, const uint64_t new_capacity) {
    rb_status_t status     = rb_err;
    void       *new_buffer = NULL;
    uint64_t    count      = 0;
    uint64_t    idx        = 0;
    uint64_t    src_idx    = 0;
    uint8_t    *src        = NULL;
    uint8_t    *dest       = NULL;

    dbg_print(DBG, "Resizing ring buffer");

    dbg_check_goto(WARN, NULL == ring_buff, invalid_args, "Invalid ring buffer");
    dbg_check_goto(WARN, NULL == ring_buff->buffer, invalid_args, "Invalid ring buffer buffer");
    dbg_check_goto(WARN, 0 == new_capacity, invalid_args, "Invalid new capacity");
    dbg_check_goto(WARN,
                   new_capacity < ring_buff->capacity,
                   invalid_args,
                   "New capacity is less than current capacity");

    new_buffer = calloc(new_capacity, ring_buff->element_size);
    dbg_check_goto(WARN, NULL == new_buffer, end, "Failed to allocate memory for new ring buffer buffer");

    count = ring_buff->count;

    while (idx < count) {
        src_idx = (ring_buff->head + idx) % ring_buff->capacity;
        src     = (uint8_t *) ring_buff->buffer + src_idx * ring_buff->element_size;
        dest    = (uint8_t *) new_buffer + (idx * ring_buff->element_size);
        memcpy(dest, src, ring_buff->element_size);
        idx++;
    }

    free(ring_buff->buffer);
    ring_buff->buffer   = new_buffer;
    ring_buff->capacity = new_capacity;
    ring_buff->head     = 0;
    ring_buff->tail     = count % new_capacity;
    ring_buff->full     = count == new_capacity;

    dbg_print(DBG, "Resized ring buffer");
    status = rb_ok;
    goto end;

invalid_args:
    status = rb_bad_args;
end:
    return status;
}
