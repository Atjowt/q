#ifndef Q_H
#define Q_H

#include <stddef.h>
#include <stdbool.h>

#endif // Q_H

#define _Q_GLUE2(X, Y) X ## Y
#define _Q_GLUE(X, Y) _Q_GLUE2(X, Y)

#ifndef Q_MALLOC_FN
#define Q_MALLOC_FN malloc
#endif

#ifndef Q_FREE_FN
#define Q_FREE_FN free
#endif

#ifndef Q_ID
#error "Q_ID not defined. Please define a type ID before this include, e.g '#define Q_ID IntQueue'"
#endif

#ifndef Q_T
#error "Q_T not defined. Please define an item type before this include, e.g '#define Q_T int'"
#endif

/*
The main queue structure.
Intended to be initialized through the *_init function.
Modifying fields manually may break things so avoid doing that.
Reading fields such as length or capacity however is OK and intended.
*/
typedef struct Q_ID {
	Q_T* buffer;
	size_t left;
	size_t right;
	size_t length;
	size_t capacity;
} Q_ID;

#define _Q_API(FN) _Q_GLUE(Q_ID, _ ## FN)

/*
Initializes the queue with a buffer and initial capacity.
The capacity refers to the maximum number of items the queue can hold, not a size in bytes. It should not be 0.
If `buffer` is dynamically allocated (e.g malloc/calloc) there are special *_dynamic functions available.
If you want you can provide your own malloc/free functionality by defining the Q_MALLOC_FN and Q_FREE_FN macros.
*/
void _Q_API(init)(Q_ID* q, Q_T* buffer, size_t capacity) {
	q->buffer = buffer;
	q->capacity = capacity;
	q->left = 0;
	q->right = 0;
	q->length = 0;
}

/*
Frees the allocated buffer using Q_FREE_FN, unless specified this will be just `free(q.buffer)`.
Requires buffer to be dynamically allocated (e.g malloc/calloc).
*/
void _Q_API(dynamic_free)(Q_ID* q) {
	Q_FREE_FN(q->buffer);
}

/*
Gets a reference to the item at a specific index in the queue.
This is the intended way to index into the queue; don't do `q.buffer[index]`.
Accessing out of bounds is undefined behavior.
*/
Q_T* _Q_API(index)(Q_ID* q, size_t index) {
	return &q->buffer[(q->left + index) % q->capacity];
}

/*
Returns true if the queue has reached full capacity, otherwise false.
*/
bool _Q_API(is_full)(const Q_ID* q) {
	return q->length >= q->capacity;
}

/*
Returns true if the queue has no items, otherwise false.
*/
bool _Q_API(is_empty)(const Q_ID* q) {
	return q->length == 0;
}

/*
Increases the capacity of the queue by `extra_capacity` items, reallocating the buffer.
Requires buffer to be dynamically allocated (e.g malloc/calloc).
*/
void _Q_API(dynamic_grow_capacity)(Q_ID* q, size_t extra_capacity) {
	size_t new_capacity = q->capacity + extra_capacity;
	Q_T* new_buffer = (Q_T*)Q_MALLOC_FN(new_capacity * sizeof(Q_T));
	for (size_t i = 0; i < q->length; i++) {
		new_buffer[i] = *_Q_API(index)(q, i);
	}
	Q_FREE_FN(q->buffer);
	q->buffer = new_buffer;
	q->capacity = new_capacity;
	q->left = 0;
	q->right = q->length;
}

/*
Adds an item to the right of the queue.
Calling this function when the queue is full is undefined behavior.
*/
void _Q_API(push_right)(Q_ID* q, Q_T item) {
	q->buffer[q->right] = item;
	q->right = (q->right == q->capacity - 1) ? 0 : q->right + 1;
	q->length++;
}

/*
Tries to add an item to the right of the queue, but fails if the queue is full.
Returns true if the item was added successfully, otherwise false.
*/
bool _Q_API(try_push_right)(Q_ID* q, Q_T item) {
	if (_Q_API(is_full)(q)) return false;
	_Q_API(push_right)(q, item);
	return true;
}

/*
Adds an item to the right of the queue, growing if needed (requires buffer to be dynamically allocated, e.g malloc/calloc).
*/
void _Q_API(dynamic_push_right)(Q_ID* q, Q_T item) {
	if (_Q_API(is_full)(q)) {
		_Q_API(dynamic_grow_capacity)(q, q->capacity);
	}
	_Q_API(push_right)(q, item);
}

/*
Removes and returns an item from the right of the queue.
Calling this function when the queue is empty is undefined behavior.
*/
Q_T _Q_API(pop_right)(Q_ID* q) {
	q->right = (q->right == 0) ? q->capacity - 1 : q->right - 1;
	q->length--;
	return q->buffer[q->right];
}

/*
Tries to remove and return an item from the right of the queue, but fails if the queue is empty.
The item is written to `out_item` which therefore may not be NULL.
Returns true if the item was successfully removed, otherwise false.
*/
bool _Q_API(try_pop_right)(Q_ID* q, Q_T* out_item) {
	if (_Q_API(is_empty)(q)) return false;
	*out_item = _Q_API(pop_right)(q);
	return true;
}

/*
Adds an item to the left of the queue.
Calling this function when the queue is full is undefined behavior.
*/
void _Q_API(push_left)(Q_ID* q, Q_T item) {
	q->left = (q->left == 0) ? q->capacity - 1 : q->left - 1;
	q->buffer[q->left] = item;
	q->length++;
}

/*
Tries to add an item to the left of the queue, but fails if the queue is full.
Returns true if the item was added successfully, otherwise false.
*/
bool _Q_API(try_push_left)(Q_ID* q, Q_T item) {
	if (_Q_API(is_full)(q)) return false;
	_Q_API(push_left)(q, item);
	return true;
}

/*
Adds an item to the left of the queue, growing if needed.
Requires buffer to be dynamically allocated (e.g malloc/calloc).
*/
void _Q_API(dynamic_push_left)(Q_ID* q, Q_T item) {
	if (_Q_API(is_full)(q)) {
		_Q_API(dynamic_grow_capacity)(q, q->capacity);
	}
	_Q_API(push_left)(q, item);
}

/*
Removes and returns an items from the left of the queue.
Calling this function when the queue is empty is undefined behavior.
*/
Q_T _Q_API(pop_left)(Q_ID* q) {
	Q_T item = q->buffer[q->left];
	q->left = (q->left == q->capacity - 1) ? 0 : q->left + 1;
	q->length--;
	return item;
}

/*
Tries to remove and return an item from the left of the queue, but fails if the queue is empty.
The item is written to `out_item` which therefore may not be NULL.
Returns true if the item was successfully removed, otherwise false.
*/
bool _Q_API(try_pop_left)(Q_ID* q, Q_T* out_item) {
	if (_Q_API(is_empty)(q)) return false;
	*out_item = _Q_API(pop_left)(q);
	return true;
}

#undef _Q_GLUE2
#undef _Q_GLUE
#undef _Q_API

#undef Q_T
#undef Q_ID
