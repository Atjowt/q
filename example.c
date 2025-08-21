#include <stdio.h>
#include <stdlib.h>

#define Q_ID IntQueue
#define Q_T int
#include "q.h"

// macros are undefined after include and can be defined again
#define Q_ID NameQueue
#define Q_T char*
#include "q.h"

int main(void) {

	IntQueue q;
	IntQueue_init(&q, (int[32]){0}, 32); // initialize with static buffer

	for (int x = 1; x <= 32; x++) {
		printf("push %d\n", x);
		IntQueue_push_right(&q, x);
	}

	for (size_t i = 0; i < q.length; i++) {
		int* item = IntQueue_index(&q, i); // returns a pointer
		*item *= 2;
	}

	int x;
	while (IntQueue_try_pop_right(&q, &x)) {
		printf("pop %d\n", x);
	}

	// no need to free here since the buffer was statically allocated, just reinitialize
	IntQueue_init(&q, malloc(1 * sizeof(int)), 1); // allocate dynamically this time

	for (int x = 1; x <= 10000000; x++) {
		IntQueue_dynamic_push_left(&q, x); // will resize if needed
	}

	printf("length: %zu, capacity: %zu\n", q.length, q.capacity);

	IntQueue_dynamic_free(&q); // now we need to free since the buffer was malloced

	return 0;
}
