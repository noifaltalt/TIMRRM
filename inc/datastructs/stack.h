#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>

#include "datastructs/dynamic_array.h"

#define STACK_DEFINE(Type) \
typedef struct Stack_##Type { \
	size_t top; \
	DynamicArray_##Type* array; \
} Stack_##Type; \
\
Stack_##Type* stackInit_##Type() { \
	Stack_##Type* stack = SDL_malloc(sizeof(Stack_##Type)); \
	if (stack == NULL) return NULL; \
\
	size_t initial_size = 1024; \
	stack->array = dynamicArrayInit_##Type(initial_size); \
	if (stack->array == NULL) { \
		SDL_free(stack); \
		return NULL; \
	} \
\
	stack->top = 0; \
\
	return stack; \
} \
\
bool stackPush_##Type(Stack_##Type* stack, const Type* data) { \
	if (dynamicArrayWrite_##Type(stack->array, (stack->top + 1), data)) { \
		stack->top++; \
		return true; \
	} \
	else return false; \
} \
\
const Type* stackPop_##Type(Stack_##Type* stack) { \
	if (stack->top == 0) return NULL; \
	return dynamicArrayRead_##Type(stack->array, stack->top--); \
} \
\
const Type* stackPeek_##Type(Stack_##Type* stack) { \
	if (stack->top == 0) return NULL; \
	return dynamicArrayRead_##Type(stack->array, stack->top); \
} \
\
void stackClear_##Type(Stack_##Type* stack) { \
	stack->top = 0; \
	return; \
} \
\
void stackDestroy_##Type(Stack_##Type* stack) { \
	dynamicArrayDestroy_##Type(stack->array); \
	SDL_free(stack); \
	return; \
}

#define STACK_DECLARE(Type) \
typedef struct _Stack_##Type Stack_##Type; \
extern Stack_##Type* stackInit_##Type(); \
extern bool stackPush_##Type(Stack_##Type* stack, const Type* data); \
extern const Type* stackPop_##Type(Stack_##Type* stack); \
extern const Type* stackPeek_##Type(Stack_##Type* stack); \
extern void stackClear_##Type(Stack_##Type* stack); \
extern void stackDestroy_##Type(Stack_##Type* stack);

#endif
