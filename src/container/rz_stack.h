/*********************************************************************************************************
 *  ------------------------------------------------------------------------------------------------------
 *  file description
 *  ------------------------------------------------------------------------------------------------------
 *         @file  stack.h
 *         @unit  stack
 *        @brief  This is a C language stack
 *       @author  Lamdonn
 *      @version  v1.0.0
 *      @license  GPL-2.0
 *    @copyright  Copyright (C) 2023 Lamdonn.
 ********************************************************************************************************/
#pragma once

#include <stdlib.h>

#ifdef __cplusplus
extern "C"
{
#endif

/* stack type definition, hiding structural members, not for external use */

typedef struct rz_stack_t rz_stack_t;

/**
 *  @brief create a stack.
 *  @param[in] dsize: size of stack data
 *  @param[in] capacity: capacity of stack
 *  @param[in] base: allocated array or pass in `NULL` to dynamically allocate space
 *  @return stack handler or NULL fail
 */
rz_stack_t *rz_stack_create(int dsize, int capacity, void *base);

/**
 *  @brief delete a stack.
 *  @param[in] stack: stack handler
 *  @return none
 */
void rz_stack_delete(rz_stack_t *stack);

/**
 *  @brief push data into the stack.
 *  @param[in] stack: address of stack
 *  @param[in] data: the address of data
 *  @return 1 success or 0 fail
 */
int rz_stack_push(rz_stack_t *stack, void* data);

/**
 *  @brief pop data from the stack.
 *  @param[in] stack: address of stack
 *  @param[out] data: the address of data
 *  @return 1 success or 0 fail
 */
int rz_stack_pop(rz_stack_t *stack, void* data);

/**
 *  @brief clear stack.
 *  @param[in] stack: address of stack
 *  @return none
 */
void rz_stack_clear(rz_stack_t *stack);

/**
 *  @brief get stack index.
 *  @param[in] stack: address of stack
 *  @param[in] index: index of stack
 *  @return index of stack buffer or negative fail
 */
int rz_stack_index(rz_stack_t *stack, int index);

/**
 *  @brief get data address of stack.
 *  @param[in] stack: stack handler
 *  @param[in] index: index
 *  @return address of stack data or NULL fail
 */
void* rz_stack_data(rz_stack_t *stack, int index);

/**
 *  @brief get size of stack.
 *  @param[in] stack: stack handler
 *  @return size of stack
 */
int rz_stack_size(rz_stack_t *stack);

/**
 *  @brief get capacity of stack.
 *  @param[in] stack: stack handler
 *  @return capacity of stack
 */
int rz_stack_capacity(rz_stack_t *stack);

/**
 *  @brief get data size of stack.
 *  @param[in] stack: stack handler
 *  @return data size of stack
 */
int rz_stack_dsize(rz_stack_t *stack);

/**
 *  @brief check if empty.
 *  @param[in] stack: stack handler
 *  @return 1 empty or 0 not empty
 */
int rz_stack_empty(rz_stack_t *stack);

/**
 *  @brief check if full.
 *  @param[in] stack: stack handler
 *  @return 1 full or 0 not full
 */
int rz_stack_full(rz_stack_t *stack);

/**
 *  @brief A simple method for `rz_stack_create`.
 *  @param[in] type: data type
 *  @param[in] capacity: capacity of stack
 *  @return stack handler or NULL fail
 */
#define rz_stack(type, capacity)               rz_stack_create(sizeof(type), (capacity), NULL)

/**
 *  @brief A simple method for `rz_stack_delete`.
 *  @param[in] stack: stack handler
 *  @return none
 */
#define _rz_stack(stack)                       do{rz_stack_delete(stack);(stack)=NULL;}while(0)

/**
 *  @brief Random access method for stack data.
 *  @param[in] stack: stack handler
 *  @param[in] type: data type
 *  @param[in] i: index starting from stack header
 *  @return Reference to stack data
 */
#define rz_stack_at(stack, type, i)            (*(type *)rz_stack_data((stack), (i)))

#ifdef __cplusplus
}
#endif
