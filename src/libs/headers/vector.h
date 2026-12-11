#ifndef LIBS_VECTOR_H
#define LIBS_VECTOR_H
#include <stddef.h>

#include "../../kernel.h"
#include "PCI.h"

#define DEFINE_VECTOR(T) \
    typedef struct { \
        T* data; \
        size_t size; \
        size_t capacity; \
    } vector_##T; \
    static inline void vector_##T##_reserve(vector_##T* vector, size_t new_capacity) { \
        if (new_capacity > vector->capacity) { \
            T* new_data = (T*)kmalloc(new_capacity * sizeof(T)); \
            if (vector->data) { \
                memcpy(new_data, vector->data, vector->size * sizeof(T)); \
                kfree(vector->data); \
            } \
            vector->data = new_data; \
            vector->capacity = new_capacity; \
        } \
    } \
    static inline void vector_##T##_push_back(vector_##T* vector, T value) { \
        if (vector->size >= vector->capacity) { \
            vector_##T##_reserve(vector, vector->capacity == 0 ? 1 : vector->capacity * 2); \
        } \
        vector->data[vector->size++] = value; \
    } \
    static inline T vector_##T##_pop_back(vector_##T* vector) { \
        return vector->size > 0 ? vector->data[--vector->size] : (T){0}; \
    } \
    static inline void vector_##T##_clear(vector_##T* vector) { \
        vector->size = 0; \
    } \
    static inline void vector_##T##_free(vector_##T* vector) { \
        if (vector->data) { \
            kfree(vector->data); \
            vector->data = NULL; \
        } \
        vector->size = 0; \
        vector->capacity = 0; \
    } \
    static inline T vector_##T##_get(vector_##T* vector, size_t index) { \
        return index < vector->size ? vector->data[index] : (T){0}; \
    } \
    static inline vector_##T* vector_##T##_create() { \
        vector_##T* vector = (vector_##T*)kmalloc(sizeof(vector_##T)); \
        vector->data = NULL; \
        vector->size = 0; \
        vector->capacity = 0; \
        return vector; \
    } \
    static inline vector_##T* vector_##T##_create_reserved(size_t initial_capacity) { \
        vector_##T* vector = (vector_##T*)kmalloc(sizeof(vector_##T)); \
        vector->data = NULL; \
        vector->size = 0; \
        vector->capacity = 0; \
        vector_##T##_reserve(vector, initial_capacity); \
        return vector; \
    } \
    static inline vector_##T* vector_##T##_copy(vector_##T* original) { \
        vector_##T* copy = vector_##T##_create_reserved(original->capacity); \
        for (size_t i = 0; i < original->size; ++i) { \
            copy->data[i] = original->data[i]; \
        } \
        copy->size = original->size; \
        return copy; \
    } \
    static inline vector_##T* vector_##T##_from_array(T* array, size_t array_size) { \
        vector_##T* vector = vector_##T##_create(); \
        vector_##T##_reserve(vector, array_size); \
        for (size_t i = 0; i < array_size; ++i) { \
            vector->data[i] = array[i]; \
        } \
        vector->size = array_size; \
        return vector; \
    }

DEFINE_VECTOR(int);
DEFINE_VECTOR(PCI_Device);

#endif // LIBS_VECTOR_H