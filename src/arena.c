#include "../include/jcl_lib/arena.h"

#include <stdlib.h>
#include <stdint.h>



/**
 * @brief Frees all reserved memory allocated in an arena
 * @param[in] are Initialized arena
**/
static void free_arena(arena_t* are)
{
    if (are == NULL) return;
    free(are->storage);
    free(are);
}

/**
*   @brief Clears the storage buffer and leaves the arena with the default values
*   @param[in, out] are Initialized arena
*   @warning storage will be NULL afterwards and all other fields will have the default values
**/
static void clear_arena(arena_t* are)
{
    if (are == NULL) return;
    free(are->storage);
    are->storage = NULL;
    are->len = 0;
    are->size = 0;
    are->err = ARENA_OK;
}


/**
*   @brief Takes unalligned storage from the arena 
*   @param[in, out] are Initialized arena
*   @param[in] len Number of bytes to reserve
*   @return Pointer to the taken storage
*   @warning will increase the len attribute in the arena by len
**/
static void* unaligned_allocation(arena_t* const are, const size_t len)
{
    // Safe to assume both are and len are valid since the caller already validates them
    void* ptr = (char*) are->storage + are->len;
    are->len += len;
    return ptr;
}



arena_t* arena_init(const size_t size)
{
    arena_t* are = calloc(1, sizeof(arena_t));
    if (are == NULL) return NULL; // calloc failed
    
    if (arena_pinit(are, size) != ARENA_OK) {
        arena_destroy(are, true);
        return NULL;
    }
    return are;
}

arena_err_e arena_pinit(arena_t *const are, const size_t size)
{
    if (are == NULL) return ARENA_NULL_ERR;
    if (are->storage != NULL) return ARENA_STORAGE_USED_ERR;
    
    are->size = size;
    are->len = 0;
    are->err = ARENA_OK;

    // Allocates the storage buffer
    if (size == 0) return ARENA_OK;

    void* str = calloc(1, size);
    if (str == NULL) {  // calloc failed
        are->err = ARENA_ALLOC_ERR;
        are->size = 0;
        return ARENA_ALLOC_ERR;
    }
    
    are->storage = str;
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
    (free_self)? free_arena(are) : clear_arena(are);
}

void* arena_alloc(arena_t* const are, const size_t len, const size_t alignment_size)
{
    if (are == NULL || are->err != ARENA_OK || are->storage == NULL) {
        return NULL;
    }
    if (len == 0) return NULL;

    if (len > are->size - are->len) {
        are->err = ARENA_ALLOC_ERR;
        return NULL;
    }

    if (alignment_size == 0) return unaligned_allocation(are, len);
    
    // Invalid alignment
    if ((alignment_size & (alignment_size - 1)) != 0) return NULL;


    size_t remaining = are->size - are->len;
    uintptr_t addr = (uintptr_t) are->storage + are->len;
    size_t padding = (alignment_size - (addr & (alignment_size - 1))) & (alignment_size - 1);

    if (padding > remaining || len > remaining - padding) {
        are->err = ARENA_ALIGNMENT_ERR;
        return NULL;
    }

    void* ptr = (char*) are->storage + are->len + padding;
    are->len += padding + len;
    return ptr;
}
