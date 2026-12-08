#include "ringbuf/ringbuf.h"

static size_t ringbuf_next(const ringbuf_t *rb, size_t index)
{
    size_t next = index + 1U;
    return (next == rb->capacity) ? 0U : next;
}

ringbuf_status_t ringbuf_init(ringbuf_t *rb, uint8_t *storage, size_t capacity)
{
    if ((rb == NULL) || (storage == NULL)) {
        return RINGBUF_ERR_NULL;
    }
    if (capacity == 0U) {
        return RINGBUF_ERR_SIZE;
    }
    rb->storage = storage;
    rb->capacity = capacity;
    ringbuf_reset(rb);
    return RINGBUF_OK;
}

ringbuf_status_t ringbuf_push(ringbuf_t *rb, uint8_t value)
{
    if (rb == NULL) {
        return RINGBUF_ERR_NULL;
    }
    if (rb->count == rb->capacity) {
        return RINGBUF_ERR_FULL;
    }
    rb->storage[rb->head] = value;
    rb->head = ringbuf_next(rb, rb->head);
    rb->count++;
    return RINGBUF_OK;
}

ringbuf_status_t ringbuf_pop(ringbuf_t *rb, uint8_t *out)
{
    ringbuf_status_t status = ringbuf_peek(rb, out);
    if (status == RINGBUF_OK) {
        rb->tail = ringbuf_next(rb, rb->tail);
        rb->count--;
    }
    return status;
}

ringbuf_status_t ringbuf_peek(const ringbuf_t *rb, uint8_t *out)
{
    if ((rb == NULL) || (out == NULL)) {
        return RINGBUF_ERR_NULL;
    }
    if (rb->count == 0U) {
        return RINGBUF_ERR_EMPTY;
    }
    *out = rb->storage[rb->tail];
    return RINGBUF_OK;
}

void ringbuf_reset(ringbuf_t *rb)
{
    if (rb != NULL) {
        rb->head = 0U;
        rb->tail = 0U;
        rb->count = 0U;
    }
}

size_t ringbuf_count(const ringbuf_t *rb)
{
    return (rb == NULL) ? 0U : rb->count;
}

bool ringbuf_is_empty(const ringbuf_t *rb)
{
    return ringbuf_count(rb) == 0U;
}

bool ringbuf_is_full(const ringbuf_t *rb)
{
    return (rb != NULL) && (rb->count == rb->capacity);
}
