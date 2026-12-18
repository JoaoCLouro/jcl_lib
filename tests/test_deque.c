#include "../include/jcl_lib/deque.h"

#include <assert.h>
#include <stddef.h>

enum { STRESS_COUNT = 1000 };


void test_deque_create_returns_empty_deque()
{
	Deque* d = deque_create();

	assert(d != NULL);
	assert(size(d) == 0);
	assert(isEmpty(d));

	deque_destroy(d);
}

void test_empty_deque_returns_null()
{
	Deque* d = deque_create();

	assert(peekFirst(d) == NULL);
	assert(peekLast(d) == NULL);
	assert(removeFirst(d) == NULL);
	assert(removeLast(d) == NULL);
	assert(size(d) == 0);

	deque_destroy(d);
}

void test_add_returns_status_codes()
{
	Deque* d = deque_create();
	int v = 1;

	assert(addFirst(d, &v) == DEQUE_OK);
	assert(addLast(d, &v) == DEQUE_OK);
	assert(size(d) == 2);

	// NULL arguments are rejected and leave the deque untouched
	assert(addFirst(d, NULL) == DEQUE_NULL_ERR);
	assert(addLast(d, NULL) == DEQUE_NULL_ERR);
	assert(addFirst(NULL, &v) == DEQUE_NULL_ERR);
	assert(addLast(NULL, &v) == DEQUE_NULL_ERR);
	assert(size(d) == 2);

	deque_destroy(d);
}

void test_double_ended_order()
{
	Deque* d = deque_create();
	int v1 = 10, v2 = 20, v3 = 30, v4 = 40;

	// Building: [30, 10, 20, 40]
	assert(addFirst(d, &v1) == DEQUE_OK);
	assert(addLast(d, &v2) == DEQUE_OK);
	assert(addFirst(d, &v3) == DEQUE_OK);
	assert(addLast(d, &v4) == DEQUE_OK);

	assert(size(d) == 4);
	assert(peekFirst(d) == &v3);
	assert(peekLast(d) == &v4);

	// Peeking does not remove anything
	assert(size(d) == 4);

	// Cross removal
	assert(removeLast(d) == &v4);
	assert(removeFirst(d) == &v3);
	assert(removeLast(d) == &v2);

	assert(peekFirst(d) == &v1);
	assert(peekLast(d) == &v1);
	assert(size(d) == 1);

	deque_destroy(d);
}

void test_single_element_resets_both_ends()
{
	Deque* d = deque_create();
	int v1 = 1, v2 = 2;

	assert(addLast(d, &v1) == DEQUE_OK);
	assert(peekFirst(d) == peekLast(d));
	assert(removeFirst(d) == &v1);
	assert(isEmpty(d));
	assert(peekFirst(d) == NULL && peekLast(d) == NULL);

	// Both ends must be usable again after the deque became empty
	assert(addFirst(d, &v2) == DEQUE_OK);
	assert(peekFirst(d) == &v2 && peekLast(d) == &v2);
	assert(removeLast(d) == &v2);
	assert(isEmpty(d));
	assert(peekFirst(d) == NULL && peekLast(d) == NULL);

	deque_destroy(d);
}

void test_queue_and_stack_order()
{
	Deque* d = deque_create();
	int vals[5] = {1, 2, 3, 4, 5};

	// addLast + removeFirst behaves as a queue
	for (int i = 0; i < 5; i++) assert(addLast(d, &vals[i]) == DEQUE_OK);
	for (int i = 0; i < 5; i++) assert(removeFirst(d) == &vals[i]);
	assert(isEmpty(d));

	// addFirst + removeFirst behaves as a stack
	for (int i = 0; i < 5; i++) assert(addFirst(d, &vals[i]) == DEQUE_OK);
	for (int i = 4; i >= 0; i--) assert(removeFirst(d) == &vals[i]);
	assert(isEmpty(d));

	// addFirst + removeLast behaves as a queue in the other direction
	for (int i = 0; i < 5; i++) assert(addFirst(d, &vals[i]) == DEQUE_OK);
	for (int i = 0; i < 5; i++) assert(removeLast(d) == &vals[i]);
	assert(isEmpty(d));

	deque_destroy(d);
}

void test_removal_unlinks_the_new_end()
{
	Deque* d = deque_create();
	int vals[4] = {1, 2, 3, 4};

	// Remove from the front first, then drain from the back
	for (int i = 0; i < 4; i++) assert(addLast(d, &vals[i]) == DEQUE_OK);
	assert(removeFirst(d) == &vals[0]);
	assert(removeLast(d) == &vals[3]);
	assert(removeLast(d) == &vals[2]);
	assert(removeLast(d) == &vals[1]);
	assert(isEmpty(d));

	DequeIterator* it = deque_iterator_create(d);
	assert(!deque_iterator_has_next(it));
	deque_iterator_destroy(it);

	// Remove from the back first, then drain from the front
	for (int i = 0; i < 4; i++) assert(addLast(d, &vals[i]) == DEQUE_OK);
	assert(removeLast(d) == &vals[3]);
	assert(removeFirst(d) == &vals[0]);
	assert(removeFirst(d) == &vals[1]);
	assert(removeFirst(d) == &vals[2]);
	assert(isEmpty(d));

	it = deque_iterator_create(d);
	assert(!deque_iterator_has_next(it));
	deque_iterator_destroy(it);

	// Both ends are usable again afterwards
	assert(addLast(d, &vals[0]) == DEQUE_OK);
	assert(peekFirst(d) == &vals[0] && peekLast(d) == &vals[0]);

	deque_destroy(d);
}

void test_generic_type_mixing()
{
	Deque* d = deque_create();
	int v = 42;
	char* s1 = "Alpha";
	char* s2 = "Omega";

	assert(addFirst(d, s1) == DEQUE_OK);
	assert(addLast(d, &v) == DEQUE_OK);
	assert(addLast(d, s2) == DEQUE_OK);

	assert(removeFirst(d) == s1);
	assert(*(int*) removeFirst(d) == 42);
	assert(removeFirst(d) == s2);
	assert(isEmpty(d));

	deque_destroy(d);
}

void test_clear_empties_the_deque()
{
	Deque* d = deque_create();
	int vals[5] = {1, 2, 3, 4, 5};

	// Clearing an empty deque is fine
	deque_clear(d);
	assert(isEmpty(d));

	for (int i = 0; i < 5; i++) assert(addLast(d, &vals[i]) == DEQUE_OK);
	deque_clear(d);
	assert(size(d) == 0);
	assert(peekFirst(d) == NULL && peekLast(d) == NULL);

	// The deque is still usable after being cleared
	assert(addLast(d, &vals[0]) == DEQUE_OK);
	assert(size(d) == 1);

	deque_destroy(d);
}

void test_destroy_accepts_null_and_non_empty()
{
	Deque* d = deque_create();
	int v = 1;

	deque_destroy(NULL);

	// Destroying a non-empty deque frees its nodes too (checked by running with a leak checker)
	assert(addLast(d, &v) == DEQUE_OK);
	assert(addFirst(d, &v) == DEQUE_OK);
	deque_destroy(d);
}

void test_many_elements_keep_order()
{
	Deque* d = deque_create();
	int values[STRESS_COUNT];

	for (int i = 0; i < STRESS_COUNT; i++) {
		values[i] = i;
		assert(addLast(d, &values[i]) == DEQUE_OK);
	}
	assert(size(d) == STRESS_COUNT);

	// Remove from both ends towards the middle
	for (int i = 0; i < STRESS_COUNT / 2; i++) {
		assert(removeFirst(d) == &values[i]);
		assert(removeLast(d) == &values[STRESS_COUNT - 1 - i]);
	}
	assert(isEmpty(d));

	deque_destroy(d);
}

void test_iterator_visits_elements_in_order()
{
	Deque* d = deque_create();
	int v1 = 100, v2 = 200;
	char* msg = "Hello Iterator";

	assert(addLast(d, &v1) == DEQUE_OK);
	assert(addLast(d, msg) == DEQUE_OK);
	assert(addLast(d, &v2) == DEQUE_OK);

	DequeIterator* it = deque_iterator_create(d);
	assert(it != NULL);

	assert(deque_iterator_has_next(it));
	assert(deque_iterator_next(it) == &v1);
	assert(deque_iterator_has_next(it));
	assert(deque_iterator_next(it) == msg);
	assert(deque_iterator_has_next(it));
	assert(deque_iterator_next(it) == &v2);

	// Exhausted
	assert(!deque_iterator_has_next(it));
	assert(deque_iterator_next(it) == NULL);
	assert(!deque_iterator_has_next(it));

	// Iterating is non-destructive
	assert(size(d) == 3);
	assert(peekFirst(d) == &v1);
	assert(peekLast(d) == &v2);

	deque_iterator_destroy(it);
	deque_destroy(d);
}

void test_iterator_on_empty_deque()
{
	Deque* d = deque_create();
	DequeIterator* it = deque_iterator_create(d);

	assert(it != NULL);
	assert(!deque_iterator_has_next(it));
	assert(deque_iterator_next(it) == NULL);

	deque_iterator_destroy(it);
	deque_destroy(d);
}

void test_iterator_after_deque_is_emptied()
{
	Deque* d = deque_create();
	int v = 1;

	// Emptied from the back
	assert(addLast(d, &v) == DEQUE_OK);
	assert(removeLast(d) == &v);
	DequeIterator* it = deque_iterator_create(d);
	assert(!deque_iterator_has_next(it));
	deque_iterator_destroy(it);

	// Emptied from the front
	assert(addFirst(d, &v) == DEQUE_OK);
	assert(removeFirst(d) == &v);
	it = deque_iterator_create(d);
	assert(!deque_iterator_has_next(it));
	deque_iterator_destroy(it);

	// Emptied with clear
	assert(addLast(d, &v) == DEQUE_OK);
	deque_clear(d);
	it = deque_iterator_create(d);
	assert(!deque_iterator_has_next(it));
	deque_iterator_destroy(it);

	deque_destroy(d);
}

void test_iterators_are_independent()
{
	Deque* d = deque_create();
	int v1 = 1, v2 = 2;

	assert(addLast(d, &v1) == DEQUE_OK);
	assert(addLast(d, &v2) == DEQUE_OK);

	DequeIterator* it1 = deque_iterator_create(d);
	DequeIterator* it2 = deque_iterator_create(d);

	assert(deque_iterator_next(it1) == &v1);
	assert(deque_iterator_next(it1) == &v2);
	// Advancing the first iterator does not move the second
	assert(deque_iterator_next(it2) == &v1);

	deque_iterator_destroy(it1);
	deque_iterator_destroy(it2);
	deque_destroy(d);
}

void test_iterator_null_handling()
{
	assert(deque_iterator_create(NULL) == NULL);
	assert(!deque_iterator_has_next(NULL));
	assert(deque_iterator_next(NULL) == NULL);

	// Destroying a NULL iterator is fine
	deque_iterator_destroy(NULL);
}

int main()
{
	test_deque_create_returns_empty_deque();
	test_empty_deque_returns_null();
	test_add_returns_status_codes();
	test_double_ended_order();
	test_single_element_resets_both_ends();
	test_queue_and_stack_order();
	test_removal_unlinks_the_new_end();
	test_generic_type_mixing();
	test_clear_empties_the_deque();
	test_destroy_accepts_null_and_non_empty();
	test_many_elements_keep_order();
	test_iterator_visits_elements_in_order();
	test_iterator_on_empty_deque();
	test_iterator_after_deque_is_emptied();
	test_iterators_are_independent();
	test_iterator_null_handling();
	return 0;
}