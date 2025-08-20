#include <string.h>

#include "queue.h"

int queue_empty(struct queue *f) { return f->read == f->write; }
int queue_size(struct queue *f) { return f->write - f->read; }
int queue_full(struct queue *f) { return queue_size(f) == f->count; }
int queue_mask(struct queue *f, int val) { return val & (f->count - 1); }

void queue_push(struct queue *f, char *item)
{
    int i = queue_mask(f, f->write);
    memcpy(&f->buffer[i * f->size], item, f->size);
    f->write++;
}

void queue_pop(struct queue *f, char *item)
{
    int i = queue_mask(f, f->read);
    memcpy(item, &f->buffer[i * f->size], f->size);
    f->read++;
}

void queue_init(struct queue *f, char *buffer, int size, int count)
{
    f->buffer = buffer;
    f->size = size;
    f->count = count;
    f->read = f->write = 0;
    memset(f->buffer, 0xff, f->size * f->count);
}
