#ifndef TEST_HEAP_H
#define TEST_HEAP_H

#include "../headers/heap.h"
#include "../headers/basic_out.h"

static inline uintptr_t heap_test_next_block_address(const void* pointer, size_t size)
{
    if (size == 0) {
        size = 1;
    }
    return (uintptr_t)pointer + heap_align_size(size) + sizeof(HeapBlock);
}

void test_heap() {
    put_screen("Testing heap allocation and deallocation...\n");
    void* ptr1 = kmalloc(100);
    if (ptr1 == NULL) put_screen("Test failed: Expected ptr1 to allocate 100 bytes.\nProblem: kmalloc returned NULL\n");

    char* ptr2 = (char*)kmalloc(200);
    if (ptr2 == NULL) put_screen("Test failed: Expected ptr2 to allocate 200 bytes.\nProblem: kmalloc returned NULL\n");

    kfree(ptr1);
    char* ptr3 = (char*)kmalloc(50);
    if (ptr3 == NULL) put_screen("Test failed: Expected ptr3 to allocate 50 bytes.\nProblem: kmalloc returned NULL\n");
    if (ptr3 != NULL && ptr1 != NULL && ptr3 != ptr1) {
        put_screen("Test failed: Expected ptr3 to reuse the freed memory from ptr1.\nProblem: It allocated a new block\n         New allocation at:      ");
        put_screen_ptr(ptr3);
        put_screen("\n         Expected allocation at: ");
        put_screen_ptr(ptr1);
        put_screen("\n");
    }

    void* ptr4 = kmalloc(300);
    if (ptr4 == NULL) put_screen("Test failed: Expected ptr4 to allocate 300 bytes.\nProblem: kmalloc returned NULL\n");
    if (ptr2 != NULL && ptr4 != NULL && (uintptr_t)ptr4 != heap_test_next_block_address(ptr2, 200)) {
        put_screen("Test failed: Expected ptr4 after ptr2's allocation block.\nProblem: Unexpected memory allocation position\n         New allocation at:      ");
        put_screen_ptr(ptr4);
        put_screen("\n         Expected allocation at: ");
        put_screen_ptr((void*)heap_test_next_block_address(ptr2, 200));
        put_screen("\n");
    }

    char* ptr5 = (char*)kmalloc(0); // Should allocate 1 byte
    if (ptr5 == NULL) {
        put_screen("Test failed: Expected ptr5 to allocate 1 byte for size 0.\nProblem: kmalloc returned NULL for size 0\n");
    }
    if (ptr3 != NULL && ptr5 != NULL && (uintptr_t)ptr5 != heap_test_next_block_address(ptr3, 50)) {
        put_screen("Test failed: Expected ptr5 after ptr3's allocation block.\nProblem: Unexpected memory allocation position\n         New allocation at:      ");
        put_screen_ptr(ptr5);
        put_screen("\n         Expected allocation at: ");
        put_screen_ptr((void*)heap_test_next_block_address(ptr3, 50));
        put_screen("\n");
    }

    char* ptr6 = (char*)kmalloc(25);
    if (ptr6 == NULL) put_screen("Test failed: Expected ptr6 to allocate 25 bytes.\nProblem: kmalloc returned NULL for 25 bytes\n");
    if (ptr4 != NULL && ptr6 != NULL && (uintptr_t)ptr6 != heap_test_next_block_address(ptr4, 300)) {
        put_screen("Test failed: Expected ptr6 after ptr4's allocation block.\nProblem: Unexpected memory allocation position\n         New allocation at:      ");
        put_screen_ptr(ptr6);
        put_screen("\n         Expected allocation at: ");
        put_screen_ptr((void*)heap_test_next_block_address(ptr4, 300));
        put_screen("\n");
    }
    char* ptr7 = (char*)kmalloc(10);
    if (ptr7 == NULL) put_screen("Test failed: Expected ptr7 to allocate 10 bytes.\nProblem: kmalloc returned NULL for 10 bytes\n");
    if (ptr6 != NULL && ptr7 != NULL && (uintptr_t)ptr7 != heap_test_next_block_address(ptr6, 25)) {
        put_screen("Test failed: Expected ptr7 after ptr6's allocation block.\nProblem: Unexpected memory allocation position\n         New allocation at:      ");
        put_screen_ptr(ptr7);
        put_screen("\n         Expected allocation at: ");
        put_screen_ptr((void*)heap_test_next_block_address(ptr6, 25));
        put_screen("\n");
    }
    char* ptr8 = (char*)kmalloc(25);
    if (ptr8 == NULL) put_screen("Test failed: Expected ptr8 to allocate 25 bytes.\nProblem: kmalloc returned NULL for 25 bytes\n");
    if (ptr7 != NULL && ptr8 != NULL && (uintptr_t)ptr8 != heap_test_next_block_address(ptr7, 10)) {
        put_screen("Test failed: Expected ptr8 after ptr7's allocation block.\nProblem: Unexpected memory allocation position\n         New allocation at:      ");
        put_screen_ptr(ptr8);
        put_screen("\n         Expected allocation at: ");
        put_screen_ptr((void*)heap_test_next_block_address(ptr7, 10));
        put_screen("\n");
    }
    put_screen("Heap allocation and deallocation tests completed.\n");
}

#endif