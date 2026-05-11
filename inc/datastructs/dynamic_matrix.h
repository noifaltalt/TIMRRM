#ifndef DYNAMIC_MATRIX_H
#define DYNAMIC_MATRIX_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <limits.h>

#include <SDL3/SDL_stdinc.h>

/* Only use once per type, otherwise declare */
#define DYNAMIC_MATRIX_DEFINE(Type) \
typedef struct _DynamicMatrix_##Type { \
	size_t x; \
	size_t y; \
 	Type* start; \
} DynamicMatrix_##Type; \
\
DynamicMatrix_##Type* dynamicMatrixInit_##Type(size_t x, size_t y) { \
	DynamicMatrix_##Type* dynamicMatrix_##Type = (DynamicMatrix_##Type*) SDL_malloc(sizeof(DynamicMatrix_##Type)); \
	if (dynamicMatrix_##Type == NULL) return NULL; \
\
	/* Fancy way of getting half the size of size_t */ \
	x = SDL_min(x, (SIZE_MAX >> (sizeof(size_t) * CHAR_BIT / 2)) / sizeof(Type)); \
	y = SDL_min(y, (SIZE_MAX >> (sizeof(size_t) * CHAR_BIT / 2)) / sizeof(Type)); \
	dynamicMatrix_##Type->start = (Type*) SDL_malloc(x * y * sizeof(Type)); \
	if (dynamicMatrix_##Type->start == NULL) { \
		SDL_free(dynamicMatrix_##Type); \
		return NULL; \
	} \
\
	dynamicMatrix_##Type->x = x; \
	dynamicMatrix_##Type->y = y; \
	SDL_memset(dynamicMatrix_##Type->start, 0, dynamicMatrix_##Type->x * dynamicMatrix_##Type->y * sizeof(Type)); \
	return dynamicMatrix_##Type; \
} \
\
/* No expand */ \
\
size_t dynamicMatrixGetX_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type) { \
	return dynamicMatrix_##Type->x; \
} \
size_t dynamicMatrixGetY_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type) { \
	return dynamicMatrix_##Type->y; \
} \
bool dynamicMatrixWrite_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type, size_t x, size_t y, const Type* data) { \
	while (x >= dynamicMatrix_##Type->x || y >= dynamicMatrix_##Type->y) return false; \
	dynamicMatrix_##Type->start[(x * dynamicMatrix_##Type->y) + y] = *data; \
	return true; \
} \
\
const Type* dynamicMatrixRead_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type, size_t x, size_t y) { \
	if (x >= dynamicMatrix_##Type->x || y >= dynamicMatrix_##Type->y) return NULL; \
	return &dynamicMatrix_##Type->start[(x * dynamicMatrix_##Type->y) + y]; \
} \
\
/* No getPointer */ \
\
void dynamicMatrixDestroy_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type) { \
	SDL_free(dynamicMatrix_##Type->start); \
	SDL_free(dynamicMatrix_##Type); \
	return; \
}

#define DYNAMIC_MATRIX_DECLARE(Type) \
typedef struct _DynamicMatrix_##Type DynamicMatrix_##Type; \
extern DynamicMatrix_##Type* dynamicMatrixInit_##Type(size_t x, size_t y); \
extern size_t dynamicMatrixGetX_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type); \
extern size_t dynamicMatrixGetY_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type); \
extern bool dynamicMatrixWrite_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type, size_t x, size_t y, const Type* data); \
extern const Type* dynamicMatrixRead_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type, size_t x, size_t y); \
extern void dynamicMatrixDestroy_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type);

#endif
