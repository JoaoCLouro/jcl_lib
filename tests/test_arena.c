#include "../include/jcl_lib/arena.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

static const size_t ALLOCATION_SIZE = 16;
static const size_t CONSUME_TIMES   = 2;
static const size_t CONSUME_CHUNK   = 4;


/**
 *  @brief Consumes the arena \CONSUME_TIMES times with chunks of \CONSUME_CHUNK bytes
 *  @param[in, out] are Initialized arena
 *  @return partially consumed arena or NULL if arena_alloc failed
 **/
static arena_t* partially_consume_arena(arena_t* are)
{
	for (size_t i = 0; i < CONSUME_TIMES; i++) {
		if (arena_alloc(are, CONSUME_CHUNK, 0) == NULL) return NULL;
	}
	return are;
}

/**
 *  @brief Measures the total number of bytes of the buffer in an arena
 *  @param[in, out] are Arena or NULL
 *  @return number of bytes of the buffer (0 if there is none), leaving the arena reset
 **/
static size_t measure_arena_size(arena_t* are)
{
	size_t size = 0;

	if (are == NULL) return 0;
	arena_reset(are);
	while (arena_alloc(are, 1, 0) != NULL) size++;
	arena_reset(are);
	return size;
}


void test_arena_inits_return_arenas()
{
	arena_t* are = arena_init(ALLOCATION_SIZE);

	assert(are != NULL);
	assert(are->err == ARENA_OK);
	assert(measure_arena_size(are) == ALLOCATION_SIZE);

	arena_destroy(are, true);
}

void test_arena_pinit_initializes_caller_arena()
{
	arena_t are = {0};

	assert(arena_pinit(&are, ALLOCATION_SIZE) == ARENA_OK);
	assert(measure_arena_size(&are) == ALLOCATION_SIZE);

	// Storage already in use and NULL arenas are rejected
	assert(arena_pinit(&are, ALLOCATION_SIZE) == ARENA_STORAGE_USED_ERR);
	assert(arena_pinit(NULL, ALLOCATION_SIZE) == ARENA_NULL_ERR);

	// destroy(false) only frees the storage, so it is safe on a stack arena
	arena_destroy(&are, false);
	assert(are.storage == NULL);
}

void test_arena_zero_size_has_no_storage()
{
	arena_t* are = arena_init(0);

	assert(are != NULL);
	assert(arena_alloc(are, 1, 0) == NULL);
	assert(are->err == ARENA_OK);

	arena_destroy(are, true);
}

void test_arena_reset_clear_arenas()
{
	arena_t* const are = arena_init(ALLOCATION_SIZE);

	char* first_allocation = arena_alloc(are, sizeof(char), 0);
	// measure_arena_size resets the arena when it is done
	measure_arena_size(are);
	char* copy_first_allocation = arena_alloc(are, sizeof(char), 0);

	assert(first_allocation == copy_first_allocation);

	arena_destroy(are, true);
}

void test_arena_reset_restores_ok_status()
{
	arena_t* are = arena_init(ALLOCATION_SIZE);

	// Fill the arena, the next allocation fails and sets the error
	assert(arena_alloc(are, ALLOCATION_SIZE, 0) != NULL);
	assert(arena_alloc(are, 1, 0) == NULL);
	assert(are->err == ARENA_ALLOC_ERR);

	arena_reset(are);
	assert(are->err == ARENA_OK);
	assert(arena_alloc(are, 1, 0) != NULL);

	arena_destroy(are, true);
}

void test_arena_destroyer_resets_and_frees()
{
	arena_t* are = arena_init(ALLOCATION_SIZE);

	assert(partially_consume_arena(are) == are);

	// destroy(false) frees the storage but keeps the struct reusable
	arena_destroy(are, false);
	assert(measure_arena_size(are) == 0);
	assert(arena_alloc(are, 1, 0) == NULL);

	assert(arena_pinit(are, ALLOCATION_SIZE) == ARENA_OK);
	assert(measure_arena_size(are) == ALLOCATION_SIZE);

	// destroy(true) frees everything, NULL is accepted by both modes
	arena_destroy(are, true);
	arena_destroy(NULL, true);
	arena_destroy(NULL, false);
}

void test_alloc()
{
	arena_t* are = arena_init(ALLOCATION_SIZE);

	size_t test_size1 = 1;
	size_t test_size2 = 2;

	char* base = arena_alloc(are, test_size1, 0);
	char* ptr  = arena_alloc(are, test_size2, 0);
	char* ptr2 = arena_alloc(are, test_size1, 0);

	assert(base != NULL);

	assert(ptr != NULL);
	assert((size_t) (ptr - base) == test_size1);

	assert(ptr2 != NULL);
	assert((size_t) (ptr2 - ptr) == test_size2);

	arena_destroy(are, true);
}

void test_alloc_exact_fit()
{
	arena_t* are = arena_init(ALLOCATION_SIZE);

	assert(arena_alloc(are, ALLOCATION_SIZE, 0) != NULL);
	assert(are->len == ALLOCATION_SIZE);
	assert(are->err == ARENA_OK);

	// Nothing is left
	assert(arena_alloc(are, 1, 0) == NULL);
	assert(are->err == ARENA_ALLOC_ERR);

	arena_destroy(are, true);
}

void test_alloc_failure_keeps_state()
{
	arena_t* are = arena_init(ALLOCATION_SIZE);

	char* first = arena_alloc(are, 4, 0);
	assert(first != NULL);

	assert(arena_alloc(are, SIZE_MAX, 0) == NULL);
	assert(are->err == ARENA_ALLOC_ERR);
	assert(are->len == 4);
	assert(are->size == ALLOCATION_SIZE);

	// The error is sticky until the arena is reset
	assert(arena_alloc(are, 1, 0) == NULL);
	arena_reset(are);
	assert(arena_alloc(are, 4, 0) == first);

	arena_destroy(are, true);
}

void test_alloc_zero_len_and_null_arena()
{
	arena_t* are = arena_init(ALLOCATION_SIZE);

	assert(arena_alloc(are, 0, 0) == NULL);
	assert(are->err == ARENA_OK);
	assert(are->len == 0);

	assert(arena_alloc(NULL, 1, 0) == NULL);

	arena_destroy(are, true);
}

void test_alloc_returns_aligned_pointers()
{
	const size_t alignments[] = {1, 2, 4, 8, 16, 32, 64};
	arena_t* are = arena_init(256);

	for (size_t i = 0; i < sizeof(alignments) / sizeof(alignments[0]); i++) {
		size_t alignment = alignments[i];

		// An odd sized allocation first forces the next one to need padding
		assert(arena_alloc(are, 1, 0) != NULL);
		void* ptr = arena_alloc(are, 8, alignment);

		assert(ptr != NULL);
		assert((uintptr_t) ptr % alignment == 0);
		arena_reset(are);
	}

	arena_destroy(are, true);
}

void test_alloc_padding_is_consumed()
{
	arena_t* are = arena_init(ALLOCATION_SIZE);
	char* base = are->storage;

	assert(arena_alloc(are, 1, 0) == base);
	// 3 bytes of padding take the next 4 byte aligned slot
	assert(arena_alloc(are, 4, 4) == base + 4);
	assert(are->len == 8);

	arena_destroy(are, true);
}

void test_alloc_aligned_when_already_aligned()
{
	arena_t* are = arena_init(ALLOCATION_SIZE);

	// The start of the storage is aligned for any common type, so no padding is needed
	assert(arena_alloc(are, 4, 8) == are->storage);
	assert(are->len == 4);

	arena_destroy(are, true);
}

void test_alloc_padding_only_failure()
{
	arena_t* are = arena_init(ALLOCATION_SIZE);

	assert(arena_alloc(are, 15, 0) != NULL);
	// 1 byte fits on its own but the padding to reach 8 byte alignment does not
	assert(arena_alloc(are, 1, 8) == NULL);
	assert(are->err == ARENA_ALIGNMENT_ERR);
	assert(are->len == 15);

	arena_destroy(are, true);
}

void test_alloc_invalid_alignment()
{
	arena_t* are = arena_init(ALLOCATION_SIZE);

	// An invalid alignment is a caller bug, it does not poison the arena
	assert(arena_alloc(are, 4, 3) == NULL);
	assert(are->err == ARENA_OK);
	assert(are->len == 0);
	assert(arena_alloc(are, 4, 0) != NULL);

	arena_destroy(are, true);
}

void test_alloc_invalid_alignment_and_oversize()
{
	arena_t* are = arena_init(ALLOCATION_SIZE);

	// The capacity check runs before the alignment validation
	assert(arena_alloc(are, 100, 3) == NULL);
	assert(are->err == ARENA_ALLOC_ERR);
	assert(arena_alloc(are, 1, 0) == NULL);

	arena_reset(are);
	assert(arena_alloc(are, 1, 0) != NULL);

	arena_destroy(are, true);
}

int main()
{
	test_arena_inits_return_arenas();
	test_arena_pinit_initializes_caller_arena();
	test_arena_zero_size_has_no_storage();
	test_arena_reset_clear_arenas();
	test_arena_reset_restores_ok_status();
	test_arena_destroyer_resets_and_frees();
	test_alloc();
	test_alloc_exact_fit();
	test_alloc_failure_keeps_state();
	test_alloc_zero_len_and_null_arena();
	test_alloc_returns_aligned_pointers();
	test_alloc_padding_is_consumed();
	test_alloc_aligned_when_already_aligned();
	test_alloc_padding_only_failure();
	test_alloc_invalid_alignment();
	test_alloc_invalid_alignment_and_oversize();
	return 0;
}