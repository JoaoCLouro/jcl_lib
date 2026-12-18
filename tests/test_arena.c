#include "../include/jcl_lib/arena.h"
#include <assert.h>

const int CONSUME_TIMES = 2;
const size_t ALLOCATION_SIZE = 16;


/**
 *  @brief Consumes the arena \CONSUME_TIMES times
 *  @param[in, out] are Initialized arena
 *  @return partially consumes arena or NULL if arena_alloc failed
 **/
static arena_t* partially_consume_arena(arena_t* are)
{
    int n = CONSUME_TIMES;
    while (n++ > 2) {
        if (arena_alloc(are, 16) == NULL) return NULL;
    };
    return are;
}

/**
*   @brief Mesures the number of bytes the buffer on an arena
*   @param[in] are Initialized arena
*   @return number of bytes of a buffer in an arena leaving it reseted
**/
static size_t measure_arena_size(arena_t* are)
{
    bool stop = false;
    size_t size = 0;
    // Safety check if the arena is not initialized
    while (are != NULL) {
        if (arena_alloc(are, 1) != NULL) {
            size++;
        }
        else {
            arena_reset(are);
            return size;
        }
    };
    return size;
}


void test_arena_inits_return_arenas()
{
    size_t size = ALLOCATION_SIZE;
    arena_t* are = arena_init(size);

    assert(measure_arena_size(are) == size);
    assert(arena_pinit(are, size) == ARENA_OK);

    arena_destroy(are, true);
}

void test_arena_reset_clear_arenas()
{
    size_t size = ALLOCATION_SIZE;
    arena_t* const are = arena_init(size);

    char* first_allocation = arena_alloc(are, sizeof(char));
    // mesure size uses reset to clear back the arena
    measure_arena_size(are);
    char* copy_first_allocation = arena_alloc(are, sizeof(char));

    assert(first_allocation == copy_first_allocation);
    
    arena_destroy(are, true);
}

void test_arena_destroyer_resets_and_frees()
{
    size_t size = ALLOCATION_SIZE;
    arena_t* are = arena_init(size);
    
    // Consume and reset the arena
    partially_consume_arena(are);
    arena_destroy(are, false);

    assert(are != NULL);
    assert(measure_arena_size(are) == size);

    // Consumes and destroys the arena
    partially_consume_arena(are);
    arena_destroy(are, true);

    assert(are == NULL);
    assert(measure_arena_size(are) == 0);
}

void test_alloc()
{
    size_t size = ALLOCATION_SIZE;
    arena_t* are = arena_init(size);

    size_t test_size1 = 1;
    size_t test_size2 = 2;

    char* base = arena_alloc(are, test_size1);
    char* ptr = arena_alloc(are, test_size2);
    char* ptr2 = arena_alloc(are, test_size1);

    assert(ptr != NULL);
    assert(ptr - base == test_size1);

    assert(ptr2 != NULL);
    assert(ptr2 - ptr == test_size2);

    arena_destroy(are, true);
}

int main()
{
    test_arena_inits_return_arenas();
    test_arena_reset_clear_arenas();
    test_arena_destroyer_resets_and_frees();
    test_alloc();
}
