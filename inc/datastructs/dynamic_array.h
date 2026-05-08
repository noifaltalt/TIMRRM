#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#include <SDL3/SDL_stdinc.h>

/* Only use once per type, otherwise declare */
#define DYNAMIC_ARRAY_DEFINE(Type) \
typedef struct _DynamicArray_##Type { \
	size_t capacity; \
 	Type* start; \
} DynamicArray_##Type; \
\
DynamicArray_##Type* dynamicArrayInit_##Type(size_t capacity) { \
	DynamicArray_##Type* dynamicArray_##Type = (DynamicArray_##Type*) SDL_malloc(sizeof(DynamicArray_##Type)); \
	if (dynamicArray_##Type == NULL) return NULL; \
\
	capacity = SDL_min(capacity, SIZE_MAX / sizeof(Type)); \
	dynamicArray_##Type->start = (Type*) SDL_malloc(capacity * sizeof(Type)); \
	if (dynamicArray_##Type->start == NULL) { \
		SDL_free(dynamicArray_##Type); \
		return NULL; \
	} \
\
	dynamicArray_##Type->capacity = capacity; \
	SDL_memset(dynamicArray_##Type->start, 0, dynamicArray_##Type->capacity * sizeof(Type)); \
	return dynamicArray_##Type; \
} \
\
bool dynamicArrayExpand_##Type(DynamicArray_##Type* dynamicArray_##Type) { \
	Type* tmp_start = NULL; \
	size_t tmp_capacity = 0; \
	/* Try to expand array by 2, and if not decrease by max_tries steps */ \
	const int max_tries = 8; \
	for (int i = 1; i <= max_tries && tmp_start == NULL; i++) { \
		tmp_capacity = dynamicArray_##Type->capacity + (dynamicArray_##Type->capacity/i); \
		/* Implict checking for size_t overflowing and accidental shrinking */ \
		tmp_capacity = SDL_clamp( \
			dynamicArray_##Type->capacity + 1, \
			tmp_capacity, \
			SIZE_MAX / sizeof(Type) \
		); \
\
		tmp_start = (Type*) SDL_realloc(dynamicArray_##Type->start, tmp_capacity * sizeof(Type)); \
	} \
\
	if (tmp_start == NULL) return false; \
	/* recalloc - set new memory to 0 */ \
	else { \
		dynamicArray_##Type->start = tmp_start; \
		SDL_memset(dynamicArray_##Type->start + dynamicArray_##Type->capacity, 0, (tmp_capacity - dynamicArray_##Type->capacity) * sizeof(Type)); \
		dynamicArray_##Type->capacity = tmp_capacity; \
		return true; \
	} \
} \
\
size_t dynamicArrayGetCapacity_##Type(DynamicArray_##Type* dynamicArray_##Type) { \
	return dynamicArray_##Type->capacity; \
} \
\
bool dynamicArrayWrite_##Type(DynamicArray_##Type* dynamicArray_##Type, size_t index, const Type* data) { \
	while (index >= dynamicArray_##Type->capacity) { \
		if (dynamicArrayExpand_##Type(dynamicArray_##Type) == false) return false; \
	} \
	dynamicArray_##Type->start[index] = *data; \
	return true; \
} \
\
const Type* dynamicArrayRead_##Type(DynamicArray_##Type* dynamicArray_##Type, size_t index) { \
	if (index >= dynamicArray_##Type->capacity) return NULL; \
	return &dynamicArray_##Type->start[index]; \
} \
\
Type* dynamicArrayGetPointer_##Type(DynamicArray_##Type* dynamicArray_##Type) { \
	return dynamicArray_##Type->start; \
} \
\
void dynamicArrayDestroy_##Type(DynamicArray_##Type* dynamicArray_##Type) { \
	SDL_free(dynamicArray_##Type->start); \
	SDL_free(dynamicArray_##Type); \
	return; \
}


#define DYNAMIC_ARRAY_DECLARE(Type) \
typedef struct _DynamicArray_##Type DynamicArray_##Type; \
extern DynamicArray_##Type* dynamicArrayInit_##Type(size_t capacity); \
extern bool dynamicArrayExpand_##Type(DynamicArray_##Type* dynamicArray_##Type); \
extern size_t dynamicArrayGetCapacity_##Type(DynamicArray_##Type* dynamicArray_##Type); \
extern bool dynamicArrayWrite_##Type(DynamicArray_##Type* dynamicArray_##Type, size_t index, const Type* data); \
extern const Type* dynamicArrayRead_##Type(DynamicArray_##Type* dynamicArray_##Type, size_t index); \
extern Type* dynamicArrayGetPointer_##Type(DynamicArray_##Type* dynamicArray_##Type); \
extern void dynamicArrayDestroy_##Type(DynamicArray_##Type* dynamicArray_##Type);


#endif
