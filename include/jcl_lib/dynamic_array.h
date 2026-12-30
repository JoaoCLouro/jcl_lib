#ifndef DYN_ARRAY
#define DYN_ARRAY

#include <stddef.h>
#include "./base.h"

typedef struct dyn_array_t {
    size_t length;          // Allocated space
    size_t size;            // Used space
    size_t elem_size;       // Size of each elements (all same size)
    dyn_array_err_e status; // Status of the array based on the last executed operation
    void* array;            // array
} dyn_array_t;



/**
*   @brief Initializes a dynamic array
*   @param[in] capacity     Amount of elements to allocate 
*   @param[in] element_size Amount of bytes each element will take
*   @return dynamic array with given capacity for elements of a certain size
*   @warning if `element_size` is <= 0 will return NULL instead
*   @warning if `capacity` is <= 0 will return NULL instead
*   @warning Sets `status` to DYN_ARRAY_OK if successful and to DYN_ARRAY_ALLOC_ERR if failed
**/
dyn_array_t* init_array(const size_t capacity, const size_t element_size);


/**
*   @brief Destroys an initialized array
*   @param[in,out] array    Initialized dynamic array
*   @warning Only destroys the array, doesn't rewrite its pointer value
**/
void destroy_dyn_array(dyn_array_t* array);


/**
*   @brief Inserts a value at the end of the array
*   @param[in,out] array    Initialized dynamic array
*   @param[in] value        Value to insert in the array
*   @warning Assumes the size of value is `elem_size`
*   @warning Will set `status` to DYN_ARRAY_INVALID_VALUE if value is NULL
*   @warning Will set `status` to DYN_ARRAY_DOUBLED if the size was doubled and successful inserted
*   @warning Will set `status` to DYN_ARRAY_OK if no extra size was needed and if the insertion succeeded
**/
void push(dyn_array_t* array, const void* value);


/**
*   @brief Removes the last element on the array
*   @param[in,out] array    Initialized dynamic array
*   @warning If size <= 0 will return NULL
*   @warning If array is not initialized will return NULL
*   @warning Will set `status` to DYN_ARRAY_NO_VALUE_TO_POP if the array was empty and return NULL
*   @warning WILL set `status` to DYN_ARRAY_EMPTY if the array was left empty after the operation
*   @warning WILL set `status` to DYN_ARRAY_OK if the array has at least one more element left after the operation
*   and the value could be correctly extracted
**/
void* pop(dyn_array_t* array);


/**
*   @brief Returns the value of the element at idx position
*   @param[in] array    Initialized dynamic array
*   @param[in] idx      Position in the array (0 indexed)
*   @warning If the size of the array is <= idx will return NULL
*   @warning idx assumes a 0 indexed array reading logic
*   @warning Returns NULL if the idx is < 0
*   @warning Will never affect `status`
**/
void* get(dyn_array_t* const array, const size_t idx);

/**
*   @brief Sets the value at idx position in the array to value
*   @param[in,out] array    Initialized dynamic array
*   @param[in] idx          Position in the array (0 indexed)
*   @param[in] value        Value to insert in the array
*   @warning If idx is not yet will not insert the value
*   @warning Assumes the size of value to be `elem_size`
*   @warning idx assumes a 0 indexed array reading logic
*   @warning If idx < 0 will not insert
*   @warning Will set `status` to DYN_ARRAY_INVALID_POSITION if idx is not currently occupied with a value
*   @warning Will set `status` to DYN_ARRAY_INVALID_VALUE if the value is NULL
*   @warning Will set `status` to DYN_ARRAY_OK if the idx'th position in the array could be replaced correctly with value
**/
void set(dyn_array_t* array, const size_t idx, const void* value);


/**
*   @brief Clears the array keeping the allocated space
*   @param[in,out] array Initialized array
*   @warning Will not free any memory allocated to the array
*   @warning Resets `length` and `size` to 0
**/
void clear(dyn_array_t* array);

#endif  // DYN_ARRAY
