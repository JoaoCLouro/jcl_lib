// A small tour of the deque. Run make first so lib/libdeque.so exists, then from the
// project root (with this file in examples/):
//
//   clang -I./include examples/deque_example.c -o examples/deque_example -L./lib -ldeque -Wl,-rpath=$PWD/lib

#include "../../include/jcl_lib/base.h"     // For the status codes
#include "../../include/jcl_lib/deque.h"    // For the deque API

#include <stdio.h>
#include <stdlib.h>

typedef struct task {
	const char* name;
	int priority;
} task;


// adds can fail (no memory, NULL argument), so every add goes through here.
// keeps main from turning into a wall of error handling
static void check(deque_err_e status)
{
	if (status == DEQUE_OK) return;
	fprintf(stderr, "deque error: %s\n", status == DEQUE_NULL_ERR ? "NULL argument" : "out of memory");
	exit(EXIT_FAILURE);
}

int main()
{
	Deque* d = deque_create();
	if (d == NULL) {
		fprintf(stderr, "could not create the deque\n");
		return EXIT_FAILURE;
	}

	// the deque only keeps pointers, it never copies or frees what you give it.
	// so these have to stay alive as long as they are inside it (they live in main, so we're fine)
	task chores[] = {
		{"write report", 2},
		{"answer email", 1},
		{"fix bug", 3},
	};

	// --- as a queue: first in, first out ---
	for (int i = 0; i < 3; i++) check(addLast(d, &chores[i]));
	printf("queued %d tasks\n", size(d));

	// peek looks at the ends without taking anything out
	task* next = peekFirst(d);
	task* newest = peekLast(d);
	printf("next up is '%s', newest is '%s'\n", next->name, newest->name);

	// something urgent shows up, so it skips the line
	task urgent = {"server is down", 10};
	check(addFirst(d, &urgent));

	// an iterator walks the deque front to back and leaves everything where it was
	DequeIterator* it = deque_iterator_create(d);
	if (it == NULL) return EXIT_FAILURE;
	while (deque_iterator_has_next(it)) {
		task* t = deque_iterator_next(it);
		printf("  - %s (priority %d)\n", t->name, t->priority);
	}
	deque_iterator_destroy(it);

	// now actually work through them
	while (!isEmpty(d)) {
		task* t = removeFirst(d);
		printf("doing: %s\n", t->name);
	}

	// --- as a stack: add and remove on the same side ---
	char* pages[] = {"home", "search", "results"};
	for (int i = 0; i < 3; i++) check(addFirst(d, pages[i]));

	// latest page is at the front, so "back" is just a removeFirst
	printf("going back from '%s'\n", (char*) removeFirst(d));
	printf("%d pages still in the history, clearing them\n", size(d));
	deque_clear(d);

	// --- two things worth knowing ---
	// NULL can't be stored, you get an error code back instead
	if (addLast(d, NULL) == DEQUE_NULL_ERR) printf("NULL was rejected\n");

	// removing from an empty deque returns NULL, which is why NULL can't be a value
	if (removeFirst(d) == NULL) printf("nothing to remove from an empty deque\n");

	// destroy frees the deque and its nodes (not the things we stored in it)
	deque_destroy(d);
	return 0;
}