#ifndef BASE_H
#define BASE_H

// status codes returned by the arena operations
typedef enum {
    ARENA_OK,
    ARENA_NULL_ERR,
    ARENA_STORAGE_USED_ERR,
    ARENA_ALLOC_ERR,
    ARENA_ALIGNMENT_ERR,
} arena_err_e;

// status codes returned by the deque operations
typedef enum {
    DEQUE_OK,
    DEQUE_NULL_ERR,
    DEQUE_ALLOC_ERR,
} deque_err_e;

// status codes returned by the dynamic array operations
typedef enum {
    DYN_ARRAY_OK,

} dyn_array_err_e;

#endif
