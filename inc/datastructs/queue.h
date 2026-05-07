#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include <stddef.h>

#include <SDL3/SDL_stdinc.h>

#include "datastructs/dynamic_array.h"

#define QUEUE_DEFINE(Type) \
typedef struct _Queue_##Type { \
	size_t front; \
	size_t back; \
	size_t count; \
	DynamicArray_##Type* array; \
} Queue_##Type; \
\
bool queueLinearizeAndExpand_##Type(Queue_##Type* queue) { \
	if (queue->count == dynamicArrayGetCapacity_##Type(queue->array)) { \
		if (queue->front != 0) { \
			Type* start = dynamicArrayGetPointer_##Type(queue->array); \
\
			/*Copy what is behind the front to a new buffer (to avoid overflows) */ \
			void* tmp_buffer = SDL_malloc(sizeof(Type) * queue->front); \
			if (tmp_buffer == NULL) return false; \
\
			SDL_memcpy( \
				tmp_buffer, \
				start, \
				sizeof(Type) * queue->front \
			); \
\
			/* Linearize */ \
			SDL_memmove( \
				start, \
				start + queue->front, \
				sizeof(Type) * (queue->count - queue->front) \
			); \
\
			/* Append what was behind front to back */ \
			SDL_memcpy( \
				start + (queue->count - queue->front), \
				tmp_buffer, \
				sizeof(Type) * queue->front \
			); \
\
			SDL_free(tmp_buffer); \
		} \
\
		/*Show it's linearized */ \
		queue->front = 0; \
		queue->back = queue->count; \
\
		/*If the queue is full and linearized only then expand */ \
		return dynamicArrayExpand_##Type(queue->array); \
	} \
	return true; \
} \
\
Queue_##Type* queueInit_##Type(void) { \
	Queue_##Type* queue = SDL_malloc(sizeof(Queue_##Type)); \
	if (queue == NULL) return NULL; \
\
	size_t initial_size = 1024; \
	queue->array = dynamicArrayInit_##Type(initial_size); \
	if (queue->array == NULL) { \
		SDL_free(queue); \
		return NULL; \
	} \
\
	queue->front = 0; \
	queue->back = 0; \
	queue->count = 0; \
\
	return queue; \
} \
\
bool queueEnqueue_##Type(Queue_##Type* queue, const Type* data) { \
	if (queueLinearizeAndExpand_##Type(queue) == false) return false; \
\
	if (dynamicArrayWrite_##Type(queue->array, queue->back, data)) { \
		queue->back = (queue->back + 1) % dynamicArrayGetCapacity_##Type(queue->array); \
		queue->count++; \
		return true; \
	} \
	else return false; \
} \
\
const Type* queueDequeue_##Type(Queue_##Type* queue) { \
	if (queue->count == 0) return NULL; \
\
	const void* data = dynamicArrayRead_##Type(queue->array, queue->front); \
	queue->front = (queue->front + 1) % dynamicArrayGetCapacity_##Type(queue->array); \
	queue->count--; \
\
	return data; \
} \
\
const Type* queuePeek_##Type(Queue_##Type* queue) { \
	if (queue->count == 0) return NULL; \
	return dynamicArrayRead_##Type(queue->array, queue->front); \
} \
\
void queueClear_##Type(Queue_##Type* queue) { \
	queue->front = 0; \
	queue->back = 0; \
	queue->count = 0; \
	return; \
} \
\
void queueDestroy_##Type(Queue_##Type* queue) { \
	dynamicArrayDestroy_##Type(queue->array); \
	SDL_free(queue); \
	return; \
}


#define QUEUE_DECLARE(Type) \
typedef struct _Queue_##Type Queue_##Type; \
extern Queue_##Type* queueInit_##Type(void); \
extern bool queueEnqueue_##Type(Queue_##Type* queue, const Type* data); \
extern const Type* queueDequeue_##Type(Queue_##Type* queue); \
extern const Type* queuePeek_##Type(Queue_##Type* queue); \
extern void queueClear_##Type(Queue_##Type* queue); \
extern void queueDestroy_##Type(Queue_##Type* queue);

#endif
