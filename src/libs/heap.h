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

static inline size_t heap_align_size(size_t size)
{
    const size_t alignment = _Alignof(max_align_t);
    const size_t remainder = size % alignment;
    if (remainder != 0) {
        size += alignment - remainder;
    }
    return size;
}

static inline void heap_initialize(void)
{
    kernel_heap_first_block = (HeapBlock *)kernel_heap_storage.bytes;
    kernel_heap_first_block->info.size = KERNEL_HEAP_SIZE - sizeof(HeapBlock);
    kernel_heap_first_block->info.next = NULL;
    kernel_heap_first_block->info.is_free = 1;
}

static inline void *kmalloc(size_t size)
{
    if (kernel_heap_first_block == NULL) {
        heap_initialize();
    }

    if (size == 0) {
        size = 1;
    }
    if (size > (size_t)-1 - (_Alignof(max_align_t) - 1)) {
        return NULL;
    }
    size = heap_align_size(size);

    for (HeapBlock *block = kernel_heap_first_block; block != NULL; block = block->info.next) {
        if (!block->info.is_free || block->info.size < size) {
            continue;
        }

        if (block->info.size - size >= sizeof(HeapBlock) + _Alignof(max_align_t)) {
            HeapBlock *split = (HeapBlock *)((unsigned char *)(block + 1) + size);
            split->info.size = block->info.size - size - sizeof(HeapBlock);
            split->info.next = block->info.next;
            split->info.is_free = 1;
            block->info.next = split;
            block->info.size = size;
        }

        block->info.is_free = 0;
        return block + 1;
    }

    return NULL;
}

static inline void kfree(void *pointer)
{
    if (pointer == NULL || kernel_heap_first_block == NULL) {
        return;
    }

    uintptr_t address = (uintptr_t)pointer;
    uintptr_t heap_start = (uintptr_t)kernel_heap_storage.bytes;
    uintptr_t heap_end = heap_start + sizeof(kernel_heap_storage.bytes);
    if (address < heap_start + sizeof(HeapBlock) || address >= heap_end) {
        return;
    }

    HeapBlock *block = kernel_heap_first_block;
    while (block != NULL && (void *)(block + 1) != pointer) {
        block = block->info.next;
    }
    if (block == NULL || block->info.is_free) {
        return;
    }

    block->info.is_free = 1;
    for (block = kernel_heap_first_block; block != NULL && block->info.next != NULL;) {
        if (block->info.is_free && block->info.next->info.is_free) {
            block->info.size += sizeof(HeapBlock) + block->info.next->info.size;
            block->info.next = block->info.next->info.next;
        } else {
            block = block->info.next;
        }
    }
}

#endif
