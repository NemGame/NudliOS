#ifndef LIBS_HEAP_H
#define LIBS_HEAP_H

#include <stddef.h>
#include <stdint.h>

#define KERNEL_HEAP_SIZE (1024u * 1024u)

typedef union HeapBlock HeapBlock;

union HeapBlock {
    struct {
        size_t size;
        HeapBlock *next;
        int is_free;
    } info;
    max_align_t alignment;
};

static union {
    max_align_t alignment;
    unsigned char bytes[KERNEL_HEAP_SIZE];
} kernel_heap_storage;

static HeapBlock *kernel_heap_first_block;

static inline size_t heap_align_size(size_t size);

static inline void heap_initialize(void);

static inline void *kmalloc(size_t size);

static inline void kfree(void *pointer);

#endif
