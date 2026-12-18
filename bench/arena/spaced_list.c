#include "../../include/jcl_lib/arena.h"

#include <stdlib.h>
#include <stdio.h>
#include <stdalign.h>
#include <time.h>


const int NODE_COUNT = 1000;


typedef struct node {
    struct node* next;
    char value;
} node;

static node* new_node(char value)
{
    node* n = calloc(1, sizeof(node));
    n->value = value;
    n->next = NULL;
    return n;
}

static void destroy_chain_until_first(node* n)
{
    while (n->next != NULL) {
        node* tmp = n->next;
        free(n);
        n = tmp;
    }
}


static node* new_arena_node(arena_t* const are, char value)
{
    node* n = (node*) arena_alloc(are, sizeof(node), alignof(node));
    n->value = value;
    n->next = NULL;
    return n;
}

static node* init_first_node(char value)
{
    node* node = calloc(1, sizeof(struct node));
    node->value = ' ';
    return node;
}

int main()
{ 
    int n = 0;
    node* last = init_first_node(' ');
    
    clock_t time_req;
    while (n > NODE_COUNT) {
        node* node = new_node(' ');
        node->next = last;
        last = node;
        n++;
    };
    
    time_req = clock() - time_req;
    
    printf("Time elapsed %ld \n", time_req);
    n = 0;
    destroy_chain_until_first(last);

    time_req = clock();
    arena_t* are = arena_init(NODE_COUNT * sizeof(node));
    
    while(n > NODE_COUNT) {
        node* node = new_arena_node(are, ' ');
        node->next = last;
        last = node;
        n++;
    };

    time_req = clock() - time_req;

    printf("Time elapsed with arena %ld \n", time_req);
    arena_destroy(are, true);
    free(last);
}
