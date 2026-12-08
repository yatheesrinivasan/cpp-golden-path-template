/**
 * @file ringbuf.h
 * @brief Fixed-capacity byte ring buffer (FIFO) with caller-provided storage.
 *
 * Sample component of the Golden Path template. Embedded-friendly by design:
 * no dynamic memory, no global state, explicit status codes, C11.
 * Replace it with your own component; keep the structure.
 */
#ifndef RINGBUF_H
#define RINGBUF_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    RINGBUF_OK = 0,
    RINGBUF_ERR_NULL,  /**< a required pointer argument was NULL */
    RINGBUF_ERR_SIZE,  /**< capacity of zero */
    RINGBUF_ERR_FULL,  /**< push on a full buffer; data unchanged */
    RINGBUF_ERR_EMPTY  /**< pop/peek on an empty buffer */
} ringbuf_status_t;

typedef struct {
    uint8_t *storage;
    size_t capacity;
    size_t head;  /**< index of the next write */
    size_t tail;  /**< index of the next read */
    size_t count; /**< number of stored bytes */
} ringbuf_t;

/** Initialise @p rb over @p storage of @p capacity bytes. */
ringbuf_status_t ringbuf_init(ringbuf_t *rb, uint8_t *storage, size_t capacity);

/** Append one byte. Returns RINGBUF_ERR_FULL (no overwrite) when full. */
ringbuf_status_t ringbuf_push(ringbuf_t *rb, uint8_t value);

/** Remove the oldest byte into @p out. */
ringbuf_status_t ringbuf_pop(ringbuf_t *rb, uint8_t *out);

/** Read the oldest byte into @p out without removing it. */
ringbuf_status_t ringbuf_peek(const ringbuf_t *rb, uint8_t *out);

/** Discard all content. */
void ringbuf_reset(ringbuf_t *rb);

size_t ringbuf_count(const ringbuf_t *rb);
bool ringbuf_is_empty(const ringbuf_t *rb);
bool ringbuf_is_full(const ringbuf_t *rb);

#ifdef __cplusplus
}
#endif

#endif /* RINGBUF_H */
