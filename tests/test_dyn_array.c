#include "../include/jcl_lib/dynamic_array.h"

#include <assert.h>
#include <stdbool.h>

static const size_t ALLOCATED_SIZE = 16;
static const size_t ELEMENTE_SIZE = 1;

/**
 *  @brief Determines if an array was allocated with the target space for its element size
 *  @param[in,out] array    Initialized array
 *  @param[in] target       Number of elements allocated in the array
 *  @param[in] elem_size    Size of each element accounted for in the array
 *  @returns true if the target was matched, false otherwise
 */
static bool array_has_correct_space(unsigned char* array, size_t target, size_t elem_size)
{
    size_t counter;
    while (array != NULL) {
        array += elem_size;
        counter++;
    }
    return counter == target;
}


void test_init_creates_correct_array()
{
    dyn_array_t* array = init_array(ALLOCATED_SIZE, ELEMENTE_SIZE);

    // Allocation was successful
    assert(array->status == DYN_ARRAY_OK);
    // Allocates the passed capacity
    assert(array->length == ALLOCATED_SIZE);
    // Initialized the array empty
    assert(array->size == 0);
    // Allocates with the passed elem_size
    assert(array->elem_size == ELEMENTE_SIZE);
    // Space allocated matches the required
    assert(array_has_correct_space((unsigned char*)array->status, ALLOCATED_SIZE, ELEMENTE_SIZE));
    destroy_dyn_array(array);
}

void test_failed_init_returns_null()
{
    // No allocated size means no array to allocate 
    dyn_array_t* array = init_array(0, ELEMENTE_SIZE);
    assert(array == NULL);
    destroy_dyn_array(array);

    // Elements with no size means no array to allocate
    array = init_array(ALLOCATED_SIZE, 0);
    assert(array == NULL);
    destroy_dyn_array(array);
}


void test_destroy_succeeds()
{
    // Array is allocated
    dyn_array_t* array = init_array(ALLOCATED_SIZE, ELEMENTE_SIZE);
    assert(array->status == DYN_ARRAY_OK);  // Array must exist to be destroyed. Asserting for extra coverage
    
    destroy_dyn_array(array);
    assert(array != NULL);      // array itself should not be NULL
    assert(array->status == DYN_ARRAY_DESTROYED);
    assert(array->length == 0);
    assert(array->size == 0);
    assert(array->elem_size == 0);
}



