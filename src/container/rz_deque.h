/*********************************************************************************************************
 *  ------------------------------------------------------------------------------------------------------
 *  file description
 *  ------------------------------------------------------------------------------------------------------
 *         @file  deque.h
 *         @unit  deque
 *        @brief  This is a C language deque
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

/* deque type definition, hiding structural members, not for external use */

typedef struct rz_deque_t rz_deque_t;

/**
 *  @brief create a deque.
 *  @param[in] dsize: size of deque data
 *  @param[in] capacity: capacity of deque
 *  @param[in] base: allocated array or pass in `NULL` to dynamically allocate space
 *  @return deque handler or NULL fail
 */
rz_deque_t *rz_deque_create(int dsize, int capacity, void *base);

/**
 *  @brief delete a deque.
 *  @param[in] deque: deque handler
 *  @return none
 */
void rz_deque_delete(rz_deque_t *deque);

/**
 *  @brief push data into the deque from the front.
 *  @param[in] deque: address of deque
 *  @param[in] data: the address of data
 *  @return 1 success or 0 fail
 */
int rz_deque_push_front(rz_deque_t *deque, void* data);

/**
 *  @brief push data into the deque from the back.
 *  @param[in] deque: address of deque
 *  @param[in] data: the address of data
 *  @return 1 success or 0 fail
 */
int rz_deque_push_back(rz_deque_t *deque, void* data);

/**
 *  @brief pop data from the deque from the front.
 *  @param[in] deque: address of deque
 *  @param[out] data: the address of data
 *  @return 1 success or 0 fail
 */
int rz_deque_pop_front(rz_deque_t *deque, void* data);

/**
 *  @brief pop data from the deque from the back.
 *  @param[in] deque: address of deque
 *  @param[out] data: the address of data
 *  @return 1 success or 0 fail
 */
int rz_deque_pop_back(rz_deque_t *deque, void* data);

/**
 *  @brief clear deque.
 *  @param[in] *deque: address of deque
 *  @return none
 */
void rz_deque_clear(rz_deque_t *deque);

/**
 *  @brief get deque index.
 *  @param[in] *deque: address of deque
 *  @param[in] index: index of deque
 *  @return index of deque buffer
 */
int rz_deque_index(rz_deque_t *deque, int index);

/**
 *  @brief get data address of deque.
 *  @param[in] deque: deque handler
 *  @param[in] index: index
 *  @return address of deque data or NULL fail
 */
void* rz_deque_data(rz_deque_t *deque, int index);

/**
 *  @brief get size of deque.
 *  @param[in] deque: deque handler
 *  @return size of deque
 */
int rz_deque_size(rz_deque_t *deque);

/**
 *  @brief get capacity of deque.
 *  @param[in] deque: deque handler
 *  @return capacity of deque
 */
int rz_deque_capacity(rz_deque_t *deque);

/**
 *  @brief get data size of deque.
 *  @param[in] deque: deque handler
 *  @return data size of deque
 */
int rz_deque_dsize(rz_deque_t *deque);

/**
 *  @brief check if empty.
 *  @param[in] deque: deque handler
 *  @return 1 empty or 0 not empty
 */
int rz_deque_empty(rz_deque_t *deque);

/**
 *  @brief check if full.
 *  @param[in] deque: deque handler
 *  @return 1 full or 0 not full
 */
int rz_deque_full(rz_deque_t *deque);

/**
 *  @brief A simple method for `rz_deque_create`.
 *  @param[in] type: data type
 *  @param[in] capacity: capacity of deque
 *  @return deque handler or NULL fail
 */
#define rz_deque(type, capacity)               rz_deque_create(sizeof(type), (capacity), NULL)

/**
 *  @brief A simple method for `rz_deque_delete`.
 *  @param[in] deque: deque handler
 *  @return none
 */
#define _rz_deque(deque)                       do{rz_deque_delete(deque);(deque)=NULL;}while(0)

/**
 *  @brief Random access method for deque data.
 *  @param[in] deque: deque handler
 *  @param[in] type: data type
 *  @param[in] i: index starting from deque header
 *  @return Reference to deque data
 */
#define rz_deque_at(deque, type, i)            (*(type *)rz_deque_data((deque), (i)))

#ifdef __cplusplus
}
#endif
