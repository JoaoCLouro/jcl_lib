#ifndef DEQUE_H
#define DEQUE_H

// status codes returned by the deque operations
typedef enum {
    DEQUE_OK,
    DEQUE_NULL_ERR,
    DEQUE_ALLOC_ERR,
} deque_err_e;

// opaque struct holding a double-ended queue of values
typedef struct Deque Deque;


/**
 * @brief Initializes the Deque structure.
 * @return Deque to release with deque_destroy or NULL if the memory allocation fails.
**/
Deque* deque_create ();


/**
 * @brief Adds an element to the head of the deque.
 * @param[in, out] d Initialized deque.
 * @param[in] value Pointer to the value to add.
 * @return DEQUE_OK on success, DEQUE_NULL_ERR if d or value is NULL or DEQUE_ALLOC_ERR if the memory allocation fails.
 * @post On success value is the first element of the deque and the size increases by one. On failure the deque is unchanged.
**/
deque_err_e addFirst (Deque *d, void *value);


/**
 * @brief Adds an element to the end of the deque.
 * @param[in, out] d Initialized deque.
 * @param[in] value Pointer to the value to add.
 * @return DEQUE_OK on success, DEQUE_NULL_ERR if d or value is NULL or DEQUE_ALLOC_ERR if the memory allocation fails.
 * @post On success value is the last element of the deque and the size increases by one. On failure the deque is unchanged.
**/
deque_err_e addLast (Deque *d, void *value);


/**
 * @brief Removes the first element of the deque and returns its value.
 * @param[in, out] d Initialized deque.
 * @return Value of the removed element or NULL if the deque is empty.
 * @pre isEmpty(d) == 0
 * @post On success the size decreases by one.
 * @warning returns NULL if the deque is empty
**/
void* removeFirst (Deque *d);


/**
 * @brief Removes the last element of the deque and returns its value.
 * @param[in, out] d Initialized deque.
 * @return Value of the removed element or NULL if the deque is empty.
 * @pre isEmpty(d) == 0
 * @post On success the size decreases by one.
 * @warning returns NULL if the deque is empty
**/
void* removeLast (Deque *d);


/**
 * @brief Returns the first value of the deque without removing it.
 * @param[in] d Initialized deque.
 * @return Value of the first element or NULL if the deque is empty.
 * @pre isEmpty(d) == 0
 * @post The deque is not modified.
 * @warning returns NULL if the deque is empty
**/
void* peekFirst (const Deque *d);


/**
 * @brief Returns the last value of the deque without removing it.
 * @param[in] d Initialized deque.
 * @return Value of the last element or NULL if the deque is empty.
 * @pre isEmpty(d) == 0
 * @post The deque is not modified.
 * @warning returns NULL if the deque is empty
**/
void* peekLast (const Deque *d);


/**
 * @brief Returns the number of elements in the deque.
 * @param[in] d Initialized deque.
 * @return Number of elements in the deque.
**/
int size (const Deque *d);


/**
 * @brief Removes all the elements of the deque.
 * @param[in, out] d Initialized deque.
 * @post The deque is empty and can still be used.
 * @warning Does not free the Deque structure itself. Use deque_destroy once the deque is no longer needed.
**/
void deque_clear (Deque *d);

/**
 * @brief Destroys the deque and frees all associated memory.
 * @param[in, out] d Initialized deque.
 * @warning Should be called when the deque is no longer needed to prevent memory leaks. Frees all nodes and the Deque structure itself, so d is invalid afterwards.
**/
void deque_destroy (Deque *d);


/**
 * @brief Checks if the deque is empty.
 * @param[in] d Initialized deque.
 * @return 1 if the deque is empty, 0 otherwise.
**/
static inline int isEmpty (const Deque *d) {return size(d) == 0;};


// opaque struct holding the iteration state over a deque
typedef struct DequeIterator DequeIterator;

/**
 * @brief Creates an iterator for the given deque.
 * @param[in] d Initialized deque.
 * @return Iterator to release with deque_iterator_destroy or NULL if the memory allocation fails or d is NULL.
**/
DequeIterator* deque_iterator_create (const Deque *d);

/**
 * @brief Returns the next element of the deque using the iterator.
 * @param[in, out] it Initialized iterator.
 * @return Value of the next element or NULL if there are no more elements or it is NULL.
 * @post On success the iterator advances to the following element.
**/
void* deque_iterator_next (DequeIterator *it);

/**
 * @brief Checks if the iterator has more elements to return.
 * @param[in] it Initialized iterator.
 * @return Non-zero if deque_iterator_next would return another element, 0 otherwise.
**/
int deque_iterator_has_next (const DequeIterator *it);

/**
 * @brief Destroys the deque iterator and frees all associated memory.
 * @param[in, out] it Initialized iterator.
 * @warning Should be called when the iterator is no longer needed to prevent memory leaks. Frees the DequeIterator structure itself and does not affect the underlying deque or its elements.
**/
void deque_iterator_destroy (DequeIterator *it);


#endif // DEQUE_H