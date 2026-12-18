#include "../../include/jcl_lib/arena.h"

#include <stdalign.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifndef NODE_COUNT
#define NODE_COUNT 1000
#endif

#ifndef ROUNDS
#define ROUNDS 10000
#endif


typedef struct node {
	struct node* next;
	char value;
} node;


static void die(const char* message)
{
	fprintf(stderr, "spaced_list: %s\n", message);
	exit(EXIT_FAILURE);
}

static long long now_ns(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (long long) ts.tv_sec * 1000000000LL + ts.tv_nsec;
}

/** Makes the compiler treat \p as used so the allocations cannot be optimized away **/
static inline void keep(void* p)
{
	__asm__ volatile("" : : "g"(p) : "memory");
}

static void report(const char* label, long long elapsed_ns)
{
	double per_node = (double) elapsed_ns / ((double) ROUNDS * NODE_COUNT);

	printf("%-34s %9.2f ms  %7.2f ns/node\n", label, (double) elapsed_ns / 1e6, per_node);
}


/** @brief Builds a chain of \count nodes allocating each one with calloc **/
static node* build_calloc_chain(size_t count)
{
	node* head = NULL;

	for (size_t i = 0; i < count; i++) {
		node* n = calloc(1, sizeof(node));
		if (n == NULL) die("calloc failed");
		n->value = (char) (' ' + i % 64);
		n->next  = head;
		head     = n;
	}
	return head;
}

/** @brief Builds a chain of \count nodes taking each one from the arena **/
static node* build_arena_chain(arena_t* const are, size_t count)
{
	node* head = NULL;

	for (size_t i = 0; i < count; i++) {
		node* n = arena_alloc(are, sizeof(node), alignof(node));
		if (n == NULL) die("arena_alloc failed");
		n->value = (char) (' ' + i % 64);
		n->next  = head;
		head     = n;
	}
	return head;
}

static void free_chain(node* n)
{
	while (n != NULL) {
		node* next = n->next;
		free(n);
		n = next;
	}
}

static size_t count_chain(const node* n)
{
	size_t count = 0;

	for (; n != NULL; n = n->next) count++;
	return count;
}


int main()
{
	long long start;

	// Sanity check: both strategies must build a chain of the expected length
	node* head = build_calloc_chain(NODE_COUNT);
	size_t calloc_count = count_chain(head);
	free_chain(head);

	arena_t* check = arena_init(NODE_COUNT * sizeof(node));
	if (check == NULL) die("arena_init failed");
	size_t arena_count = count_chain(build_arena_chain(check, NODE_COUNT));
	arena_destroy(check, true);

	if (calloc_count != NODE_COUNT || arena_count != NODE_COUNT) die("chain has the wrong length");

	printf("%d nodes per round, %d rounds (%zu byte nodes)\n", NODE_COUNT, ROUNDS, sizeof(node));

	// calloc: every node is allocated and freed on its own
	start = now_ns();
	for (int r = 0; r < ROUNDS; r++) {
		node* chain = build_calloc_chain(NODE_COUNT);
		keep(chain);
		free_chain(chain);
	}
	report("calloc + free per node", now_ns() - start);

	// arena: one arena per round, everything is released with a single destroy
	start = now_ns();
	for (int r = 0; r < ROUNDS; r++) {
		arena_t* are = arena_init(NODE_COUNT * sizeof(node));
		if (are == NULL) die("arena_init failed");
		keep(build_arena_chain(are, NODE_COUNT));
		arena_destroy(are, true);
	}
	report("arena init + alloc + destroy", now_ns() - start);

	// arena: one arena for every round, rewound with a reset (the usual way to use an arena)
	arena_t* are = arena_init(NODE_COUNT * sizeof(node));
	if (are == NULL) die("arena_init failed");
	start = now_ns();
	for (int r = 0; r < ROUNDS; r++) {
		arena_reset(are);
		keep(build_arena_chain(are, NODE_COUNT));
	}
	report("arena alloc + reset (reused)", now_ns() - start);
	arena_destroy(are, true);

	return 0;
}