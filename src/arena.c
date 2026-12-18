#include "../include/jcl_lib/arena.h"

typedef struct arena_t {
    void* storage;      // Reserverd storage
    arena_err_e err;    // Status of the last call
    size_t size;        // Capacity in bytes
    size_t len;         // Bytes allocated since initialization or reset
} arena_t;


/**
 * @brief Frees all reserved memory allocated in an arena
 * @param[in] are Initialized arena
 * @warning are will be NULL afterwards
**/
static void free_arena(arena_t* are)
{
    if (are == NULL) return;
    free(are->storage);
    free(are);
}

arena_t* arena_init(const size_t size)
{
    arena_t* are = calloc(1, sizeof(arena_t));
    // Allocates only size bytes
    // Void ptr takes different sizes between OS's
    // Deviding by sizeof void ptr makes it so only size bytes are allocated even if in a void ptr scale
    void* str = calloc(1, size/sizeof(void*));
    are->storage = str;
    if (arena_pinit(are, size) != ARENA_OK) return NULL;
    return are;
}

arena_err_e arena_pinit(arena_t *const are, const size_t size)
{
    if (are == NULL) return ARENA_NULL_ERR;
        are->size = size;
        are->len = 0;
    return ARENA_OK;
}

void arena_reset(arena_t *const are)
{
    if (are == NULL) return;
    are->len = 0;
    are->err = ARENA_OK;
}

void arena_destroy(arena_t *const are, const bool free_self)
{
    (free_self)? free_arena(are) : arena_reset(are);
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
