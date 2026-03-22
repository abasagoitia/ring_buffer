//
// Created by everythingnice on 5/10/25.
//

#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    rb_ok = 0,
    rb_bad_args,
    rb_full,
    rb_empty,
    rb_event,
    rb_err
} rb_status_t;

typedef struct {
    void    *buffer;
    uint64_t element_size;
    uint64_t capacity;
    uint64_t head;
    uint64_t tail;
    uint64_t count;
    bool     full;
} ring_buffer_t;

/**
 * @brief Initializes a ring buffer with the specified capacity and element size.
 *
 * The function dynamically allocates memory for the ring buffer structure and
 * the buffer itself, setting up internal metadata for managing the buffer. If
 * allocation fails or the provided capacity or element size is zero, the
 * function will handle the error and return a NULL pointer.
 *
 * @param capacity[in] The maximum number of elements that the ring buffer can hold.
 *                 This should be a positive non-zero value.
 * @param element_size[in] The size of an individual element in the buffer, in bytes.
 *                     This should be a positive non-zero value.
 *
 * @return A pointer to the initialized ring buffer structure (of type ring_buffer_t)
 *         on success, or NULL if an error occurs (e.g., invalid input values,
 *         memory allocation failure).
 *
 * @note Memory for the ring buffer and its internal buffer is allocated using
 *       `calloc`, ensuring that all fields are initialized to zero by default.
 *
 * @warning The capacity and element size must be non-zero values. Ensure that
 *          the application provides valid inputs to prevent initialization errors.
 *
 * @see ring_buffer_t
 */
ring_buffer_t *ring_buffer_init(uint64_t capacity, uint64_t element_size);

/**
 * Frees the memory allocated for a ring buffer and resets its structure.
 *
 * This function deallocates the internal buffer of the specified ring buffer
 * and resets all its fields to zero. If the ring buffer or its internal buffer
 * is NULL, the function logs a warning message and returns an error status.
 *
 * @param ring_buff[in,out] A pointer to the ring buffer structure to be freed.
 * @return Returns `rb_ok` on successful deallocation, `rb_bad_args` if the
 *         input argument or internal buffer is invalid, or `rb_err` for any
 *         other error conditions.
 */
rb_status_t ring_buffer_free(ring_buffer_t *ring_buff);

/**
 * @brief Checks if the provided ring buffer is full.
 *
 * This function determines if the given ring buffer is currently full.
 * If the ring buffer pointer is NULL, a warning message is logged and
 * the function returns `false` as a default value.
 *
 * @param ring_buff[in] Pointer to the ring buffer to be checked.
 *                  Must not be NULL.
 * @return `true` if the ring buffer is full, `false` otherwise or
 *         if the ring buffer pointer is NULL.
 */
bool ring_buffer_is_full(const ring_buffer_t *ring_buff);

/**
 * @brief Checks if the specified ring buffer is empty.
 *
 * This function verifies whether the given ring buffer contains any elements.
 * If the ring buffer pointer is NULL, a debug warning will be triggered, and
 * the function will return false.
 *
 * @param ring_buff[in] Pointer to the ring buffer to check.
 * @return true if the ring buffer is empty, false otherwise.
 */
bool ring_buffer_is_empty(const ring_buffer_t *ring_buff);

/**
 * @brief Pushes an element into the ring buffer.
 *
 * This function attempts to add a new element to the specified ring buffer. If the
 * buffer is full, the operation will not proceed, and an error status will be returned.
 *
 * @param[in,out] ring_buff Pointer to the ring buffer structure where the element
 *                          will be added.
 * @param[in] element Pointer to the element to be added to the ring buffer. The size
 *                    of the element must match the `element_size` of the ring buffer.
 *
 * @return rb_status_t Returns a status code indicating the result of the operation:
 * - rb_ok if the element was successfully added to the ring buffer.
 * - rb_full if the ring buffer is already full, and the element could not be added.
 * - rb_bad_args if any of the arguments (ring buffer or element) are invalid.
 * - rb_err if an unspecified error occurred.
 *
 * @note The function checks for NULL arguments and ensures that the ring buffer is not
 *       full before attempting to add the element.
 *
 * @details This function works by copying the element into the memory location reserved
 *          for the tail index in the ring buffer. After successfully adding the element,
 *          the tail index is incremented and wrapped around based on the buffer's capacity.
 *          If the tail index overlaps with the head index after this operation, the buffer
 *          is marked as full.
 *
 * @warning If the ring buffer or its buffer field is NULL, or if the input element is NULL,
 *          the function will immediately exit with an `rb_bad_args` status code.
 *
 */
rb_status_t ring_buffer_push(ring_buffer_t *ring_buff, const void *element);

/**
 * Pops an element from the ring buffer.
 *
 * Removes the element at the head of the ring buffer and stores it in the provided element pointer.
 * If the ring buffer is empty, the method returns an appropriate status.
 *
 * @param ring_buff[in,out] A pointer to the ring buffer from which the element is to be popped.
 *                  Must not be NULL and must be an initialized ring buffer.
 * @param element[out] A pointer to memory where the popped element will be stored.
 *                Must not be NULL and must have enough space for the element.
 * @return The status of the pop operation:
 *         - rb_ok: The element was successfully popped.
 *         - rb_empty: The ring buffer was empty.
 *         - rb_bad_args: One or more arguments were invalid.
 *         - rb_err: Other errors occurred (default/failure status).
 */
rb_status_t ring_buffer_pop(ring_buffer_t *ring_buff, void *element);

/**
 * @brief Peeks at the next element in the ring buffer without removing it.
 *
 * This function retrieves a copy of the element at the head of the ring buffer
 * without modifying the buffer state. If the ring buffer is empty, an appropriate
 * error status is returned.
 *
 * @param ring_buff[in] Pointer to the ring buffer structure. Must not be NULL.
 * @param element[out] Pointer to the memory where the peeked element will be stored. Must not be NULL.
 *
 * @return rb_ok if the operation was successful.
 * @return rb_empty if the ring buffer is empty and there is no element to peek at.
 * @return rb_bad_args if invalid arguments are provided (e.g., NULL pointers).
 * @return rb_err for any other general errors.
 */
rb_status_t ring_buffer_peek(const ring_buffer_t *ring_buff, void *element);

/**
 * Clears the contents of the provided ring buffer, resetting all its pointers and state.
 *
 * @param ring_buff Pointer to the ring buffer structure to be cleared.
 *                  If the pointer is NULL, the method returns an error status.
 *
 * @return Returns `rb_ok` if the operation is successful.
 *         Returns `rb_bad_args` if the provided ring buffer pointer is NULL.
 *         Returns `rb_err` in case of any other errors.
 */
rb_status_t ring_buffer_clear(ring_buffer_t *ring_buff);

/**
 * @brief Resizes the ring buffer to the specified new capacity.
 *
 * This function reallocates the internal buffer of the ring buffer to the specified
 * new capacity and retains the existing elements in their current order. The new capacity
 * must be greater than or equal to the current capacity of the ring buffer.
 *
 * @param ring_buff Pointer to the ring buffer structure to be resized.
 * @param new_capacity The new capacity for the ring buffer. Must be greater than or equal
 *                     to the current capacity.
 * @return rb_status_t A status indicating success or the type of error:
 *                     - rb_ok: Resizing succeeded.
 *                     - rb_err: General error.
 *                     - rb_bad_args: Invalid arguments provided.
 */
rb_status_t ring_buffer_resize(ring_buffer_t *ring_buff, uint64_t new_capacity);

#endif    // RING_BUFFER_H
