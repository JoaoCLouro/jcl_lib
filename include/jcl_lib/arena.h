#ifndef ARENA_H

#include <stdint.h>
#include <stddef.h>

#include "./base.h"


// struct holding allocation buffer
typedef struct arena_t arena_t;

/**
 * @brief Arena allocator initializer function.
 * @param[in] size Capacity in bytes.
 * @return Arena to release with arena_destroy or NULL if the arena object cannot be allocated.
 * @post err is ARENA_ALLOC_ERR if backing storage cannot be allocated.
**/
arena_t* arena_init(const size_t size);

/**
    * @brief Initializes Arena at the caller-provided storage.
    * @param[out] are Pre-initialized buffer.
    * @param[in] size Capacity in bytes.
    * @return ARENA_NULL_ERR or failure and ARENA_OK on success
    * @post err is ARENA_ALLOC_ERR if backing storage cannot be allocated.
**/
arena_err_e arena_pinit(arena_t* const are, const size_t size);


/**
 * @brief Discards all allocations keeping the arena storage.
 * @param[in, out] are Initialized arena.
 * @post Clear len and restore ARENA_OK. Next allocation will reuse the start.
**/
void arena_reset(arena_t* const are);

/**
 * @brief Free the arena backing storage.
 * @param[in, out] are Initialized arena or NULL.
 * @param[in] free_self Free the arena object if true or reset it if false.
**/
void arena_destroy(arena_t* const are, const bool free_self);


/**
 * @brief Reservers \len bytes untill reset or destruction.
 * @param[in, out] are Initialized arena.
 * @param[in] len Number of bytes to reserve.
 * @return Pointer to arena-owned bytes or NULL if the request does not fit.
 * @post An exact fit succeeds. Increase are->len by the requested byte count on success.
 * @post Even for a request of SIZE_MAX bytes, failure sets ARENA_ALLOC_ERR without changing len, capacity or previous allocation.
**/
void* arena_alloc(arena_t* const are, const size_t len);

#endif // ARENA_H
