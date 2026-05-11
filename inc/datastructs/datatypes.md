# Data Sructures

## General
The data structures in this directory are instantiated through macros for a certain type. There are two macros in each header, one for declaration and one for definition. The definition should be used only once, whereas the declaration can be used as many times as needed. If a data structure relies on another data structure it should be instantiated seperately.

### Example
DYNAMIC_ARRAY_DEFINE(int)
STACK_DEFINE(int)

## Dynamic Array
### extern inline DynamicArray_##Type* dynamicArrayInit_##Type(size_t capacity)
### extern inline bool dynamicArrayExpand_##Type(DynamicArray_##Type* dynamicArray_##Type)
### extern inline size_t dynamicArrayGetCapacity_##Type(DynamicArray_##Type* dynamicArray_##Type)
### extern inline bool dynamicArrayWrite_##Type(DynamicArray_##Type* dynamicArray_##Type, size_t index, const Type* data)
### extern inline const Type* dynamicArrayRead_##Type(DynamicArray_##Type* dynamicArray_##Type, size_t index)
### extern inline Type* dynamicArrayGetPointer_##Type(DynamicArray_##Type* dynamicArray_##Type)
### extern inline void dynamicArrayDestroy_##Type(DynamicArray_##Type* dynamicArray_##Type);

## Dynamic Matrix
### extern inline DynamicMatrix_##Type* dynamicMatrixInit_##Type(size_t x, size_t y)
### inline size_t dynamicMatrixGetX_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type)
### inline size_t dynamicMatrixGetY_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type)
### extern inline bool dynamicMatrixWrite_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type, size_t x, size_t y, const Type* data)
### extern inline const Type* dynamicMatrixRead_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type, size_t x, size_t y)
### extern inline void dynamicMatrixDestroy_##Type(DynamicMatrix_##Type* dynamicMatrix_##Type);

# Queue
### extern inline Queue_##Type* queueInit_##Type(void)
### extern inline bool queueEnqueue_##Type(Queue_##Type* queue, const Type* data)
### extern inline const Type* queueDequeue_##Type(Queue_##Type* queue)
### extern inline const Type* queuePeek_##Type(Queue_##Type* queue)
### extern inline void queueClear_##Type(Queue_##Type* queue)
### extern inline void queueDestroy_##Type(Queue_##Type* queue);

# Stack
### extern inline Stack_##Type* stackInit_##Type()
### extern inline bool stackPush_##Type(Stack_##Type* stack, const Type* data)
### extern inline const Type* stackPop_##Type(Stack_##Type* stack)
### extern inline const Type* stackPeek_##Type(Stack_##Type* stack)
### extern inline void stackClear_##Type(Stack_##Type* stack)
### extern inline void stackDestroy_##Type(Stack_##Type* stack);
