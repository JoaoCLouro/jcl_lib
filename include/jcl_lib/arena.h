#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>
#include <stdbool.h>

#include "./base.h"


// struct holding allocation buffer
// exposed struct for easier usability
typedef struct arena_t {
    size_t size;        // Capacity in bytes
    size_t len;         // Bytes allocated since initialization or reset
    arena_err_e err;    // Status of the last call
    void* storage;      // Reserved storage
} arena_t;


/**
 * @brief Arena allocator initializer function.
 * @param[in] size Capacity in bytes.
 * @return Arena to release with arena_destroy or NULL if the arena object or storage cannot be allocated.
 * @post will return null on failure
 * @warning if size == 0 inits an arena with no storage. It will behave as if only the arena struct was allocated
**/
arena_t* arena_init(const size_t size);

/**
    * @brief Initializes Arena at the caller-provided storage.
    * @param[out] are Pre-initialized arena with 0 initialized storage.
    * @param[in] size Capacity in bytes.
    * @return ARENA_NULL_ERR if are is NULL, ARENA_STORAGE_USED_ERR if storage is not NULL, ARENA_ALLOC_ERR if a failure to allocate happened and ARENA_OK on success
    * @post err is ARENA_ALLOC_ERR if backing storage cannot be allocated or ARENA_OK otherwise.
    * @warning are needs to be 0 initialized since it will check if storage is already used (not NULL)
    * @warning if size == 0 does not allocate any space for storage leaving the struct as is
**/
arena_err_e arena_pinit(arena_t* const are, const size_t size);


/**
 * @brief Discards all allocations keeping the arena storage.
 * @param[in, out] are Initialized arena.
 * @post Clear len and restore ARENA_OK. Next allocation will reuse the start.
**/
void arena_reset(arena_t* const are);

/**
 * @brief Destroyer for arenas.
 * If \free_self is false will leave the struct intact only freeing the storage
 * are can be reinitialized afterwards with \arena_pinit
 * @param[in, out] are Initialized arena or NULL.
 * @param[in] free_self Free the arena object if true or clear the storage if false.
**/
void arena_destroy(arena_t* const are, const bool free_self);


/**
 * @brief Reserves \len bytes until reset or destruction.
 * @param[in, out] are Initialized arena.
 * @param[in] len Number of bytes to reserve.
 * @param[in] alignment_size alignment of the type to align against (0 for no alignment or a power of two for alignment)
 * @return Pointer to arena-owned bytes or NULL if the request does not fit, is 0 len, alignment is invalid or are has an err status.
 * @post An exact fit succeeds. Increase are->len by the requested byte count on success.
 * @post On failure len, capacity and previous allocation are left unchanged.
 * @warning if len == 0 will return NULL for safety as it would be addressable even tho consuming no size in the struct
 * @warning if the number of bytes desired exceeds available capacity returns NULL setting ARENA_ALLOC_ERR in err
 * @warning if the alignment is not a valid alignment (power of two fails) will return NULL.
 * @warning if the aligned reservation exceeds the available amount of bytes returns NULL setting err to ARENA_ALIGNMENT_ERR
 * @warning checks first len for 0, then capacity available and only then alignment validation returning error status in this order
**/
void* arena_alloc(arena_t* const are, const size_t len, const size_t alignment_size);

#endif // ARENA_H
