#include "../include/jcl_lib/deque.h"
#include <stdlib.h>

// Deque structure
typedef struct DequeNode {
    void *value;
    struct DequeNode *next;
    struct DequeNode *previous;
} DequeNode;

struct Deque {
    DequeNode *first;
    DequeNode *last;
    int size;
};


Deque* deque_create ()
{
    Deque *d = malloc(sizeof(Deque));
    // Memory allocation verification
    if (d == NULL) return NULL;

    d->first = NULL;
    d->last = NULL;
    d->size = 0;
    return d;
}


deque_err_e addFirst (Deque *d, void *value)
{
    if (d == NULL || value == NULL) return DEQUE_NULL_ERR;

    DequeNode *new_node = malloc(sizeof(DequeNode));

    // Memory allocation verification
    if (new_node == NULL) return DEQUE_ALLOC_ERR;

    new_node->value = value;
    new_node->next = d->first;
    new_node->previous = NULL;
    if (!isEmpty(d)) d->first->previous = new_node;
    else d->last = new_node;
    d->first = new_node;
    d->size++;
    return DEQUE_OK;
}

deque_err_e addLast (Deque *d, void *value)
{
    if (d == NULL || value == NULL) return DEQUE_NULL_ERR;

    DequeNode *new_node = malloc(sizeof(DequeNode));

    if (new_node == NULL) return DEQUE_ALLOC_ERR;

    new_node->value = value;
    new_node->previous = d->last;
    new_node->next = NULL;
    if (!isEmpty(d)) d->last->next = new_node;
    else d->first = new_node;
    d->last = new_node;
    d->size++;
    return DEQUE_OK;
}

void* removeFirst (Deque *d) 
{
    if (isEmpty(d)) return NULL;

    DequeNode *tmp = d->first;
    void *val = tmp->value;
    d->first = tmp->next;
    d->size--;

    if (d->first != NULL) d->first->previous = NULL;
    else d->last = NULL;
    
    free(tmp);
    return val;
}

void* removeLast (Deque *d)
{
    if (isEmpty(d)) return NULL;

    DequeNode * tmp = d->last;
    void *val = tmp->value;
    d->last = tmp->previous;
    d->size--;

    if (d->last != NULL) d->last->next = NULL;
    else d->first = NULL;

    free(tmp);    
    return val;
}

void* peekFirst (const Deque *d)
{
    // Safety check for an empty deque
    if (isEmpty(d)) return NULL;
    return d->first->value;
}


void* peekLast (const Deque *d)
{
    // Safety check for an empty deque
    if (isEmpty(d)) return NULL;
    return d->last->value;
}

int size (const Deque *d) {return d->size;};

void deque_clear (Deque *d)
{
    while (!isEmpty(d))
    {
        removeFirst(d);
    }
}
void deque_destroy (Deque *d)
{
    if (d == NULL) return;
    deque_clear(d);
    free(d);
}

//----------------------------------- Deque Iterator ------------------------------------

// Deque iterator structure
struct DequeIterator {
    const Deque *deque;
    DequeNode *current;
};

DequeIterator* deque_iterator_create(const Deque *d)
{
    if (d == NULL) return NULL;

    DequeIterator *it = malloc(sizeof(DequeIterator));
    if (it == NULL) return NULL;

    it->deque = d;
    it->current = d->first;
    return it;
}

int deque_iterator_has_next (const DequeIterator *it)
{
    return (it != NULL && it->current != NULL);
}

void* deque_iterator_next (DequeIterator *it)
{
    if (it == NULL || it->current == NULL) return NULL;
    void *value = it->current->value;
    it->current = it->current->next;
    return value;
}

void deque_iterator_destroy (DequeIterator *it)
{
    if (it == NULL) return;
    free(it);
}