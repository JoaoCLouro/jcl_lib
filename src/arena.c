#include "../include/jcl_lib/arena.h"

typedef struct arena_t {
    void* storage;      // Reserverd storage
    arena_err_e err;    // Status of the last call
    size_t size;        // Capacity in bytes
    size_t len;         // Bytes allocated since initialization or reset
} arena_t;

arena_t* arena_init(const size_t size)
{
    arena_t* are = calloc(1, size);
    arena_pinit(are, size);
    return are;
}

void arena_pinit(arena_t *const are, const size_t size)
{
    if (are == NULL) {
        are->err = ARENA_ALLOC_ERR;
    }
    are->size = size;
    are->len = 0;
}

void arena_reset(arena_t *const are)
{
    are->len = 0;
    are->err = ARENA_OK;
}

void arena_destroy(arena_t *const are, const bool free_self)
{
    (free_self)? free(are) : arena_reset(are);
}

void* arena_alloc(arena_t* const are, const size_t len)
{
    if (are != NULL || are->err != ARENA_OK) {
        return NULL;
    }
    else if (len > are->size - are->len) {
        are->err = ARENA_ALLOC_ERR;
    }
    
    void* ptr = are->storage + are->len;
    are->len += len;
    return ptr;
}
