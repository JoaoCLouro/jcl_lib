#ifndef BASE_H
#define BASE_H

typedef enum {
    ARENA_OK,
    ARENA_NULL_ERR,
    ARENA_STORAGE_USED_ERR,
    ARENA_ALLOC_ERR,
    ARENA_ALIGNMENT_ERR,
} arena_err_e;

#endif
