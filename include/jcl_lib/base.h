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
    DYN_ARRAY_DESTROYED,
    DYN_ARRAY_OK,
    DYN_ARRAY_NOT_INITIALIZED,
    DYN_ARRAY_ALLOC_ERR,
    DYN_ARRAY_INVALID_VALUE,
    DYN_ARRAY_DOUBLED,
    DYN_ARRAY_NO_VALUE_TO_POP,
    DYN_ARRAY_EMPTY,
    DYN_ARRAY_INVALID_POSITION,
    DYN_ARRAY_NON_CONTINUOS_INSERTION,
    DYN_ARRAY_SHIFTED,
    DYN_ARRAY_NO_SPACE_TO_TAKE,
    DYN_ARRAY_SHRUNK,
    DYN_ARRAY_CLEARED,
} dyn_array_err_e;

#endif
