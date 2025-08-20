#ifndef QUEUE_H
#define QUEUE_H

struct queue {
    char *buffer;
    int size;  /* size of one item */
    int count; /* number of items (must 2^n) */
    volatile int read;
    volatile int write;
};

int queue_empty(struct queue *f);
int queue_size(struct queue *f);
int queue_full(struct queue *f);
void queue_push(struct queue *f, char *item);
void queue_pop(struct queue *f, char *item);
void queue_init(struct queue *f, char *buffer, int size, int count);

#endif /* QUEUE_H */
