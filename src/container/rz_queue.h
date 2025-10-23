/*********************************************************************************************************
 *  ------------------------------------------------------------------------------------------------------
 *  file description
 *  ------------------------------------------------------------------------------------------------------
 *         @file  queue.h
 *         @unit  queue
 *        @brief  This is a C language queue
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

/* queue type definition, hiding structural members, not for external use */

typedef struct rz_queue_t rz_queue_t;

/**
 *  @brief create a queue.
 *  @param[in] dsize: size of queue data
 *  @param[in] capacity: capacity of queue
 *  @param[in] base: allocated array or pass in `NULL` to dynamically allocate space
 *  @return queue handler or NULL fail
 */
rz_queue_t *rz_queue_create(int dsize, int capacity, void *base);

/**
 *  @brief delete a queue.
 *  @param[in] queue: queue handler
 *  @return none
 */
void rz_queue_delete(rz_queue_t *queue);

/**
 *  @brief push data into the queue.
 *  @param[in] queue: address of queue
 *  @param[in] data: the address of data
 *  @return 1 success or 0 fail
 */
int rz_queue_push(rz_queue_t *queue, void* data);

/**
 *  @brief pop data from the queue.
 *  @param[in] queue: address of queue
 *  @param[out] data: the address of data
 *  @return 1 success or 0 fail
 */
int rz_queue_pop(rz_queue_t *queue, void* data);

/**
 *  @brief clear queue.
 *  @param[in] queue: address of queue
 *  @return none
 */
void rz_queue_clear(rz_queue_t *queue);

/**
 *  @brief get queue index.
 *  @param[in] queue: address of queue
 *  @param[in] index: index of queue
 *  @return index of queue buffer or negative fail
 */
int rz_queue_index(rz_queue_t *queue, int index);

/**
 *  @brief get data address of queue.
 *  @param[in] queue: queue handler
 *  @param[in] index: index
 *  @return address of queue data or NULL fail
 */
void* rz_queue_data(rz_queue_t *queue, int index);

/**
 *  @brief get size of queue.
 *  @param[in] queue: queue handler
 *  @return size of queue
 */
int rz_queue_size(rz_queue_t *queue);

/**
 *  @brief get capacity of queue.
 *  @param[in] queue: queue handler
 *  @return capacity of queue
 */
int rz_queue_capacity(rz_queue_t *queue);

/**
 *  @brief get data size of queue.
 *  @param[in] queue: queue handler
 *  @return data size of queue
 */
int rz_queue_dsize(rz_queue_t *queue);

/**
 *  @brief check if empty.
 *  @param[in] queue: queue handler
 *  @return 1 empty or 0 not empty
 */
int rz_queue_empty(rz_queue_t *queue);

/**
 *  @brief check if full.
 *  @param[in] queue: queue handler
 *  @return 1 full or 0 not full
 */
int rz_queue_full(rz_queue_t *queue);

/**
 *  @brief A simple method for `rz_queue_create`.
 *  @param[in] type: data type
 *  @param[in] capacity: capacity of queue
 *  @return queue handler or NULL fail
 */
#define rz_queue(type, capacity)               rz_queue_create(sizeof(type), (capacity), NULL)

/**
 *  @brief A simple method for `rz_queue_delete`.
 *  @param[in] queue: queue handler
 *  @return none
 */
#define _rz_queue(queue)                       do{rz_queue_delete(queue);(queue)=NULL;}while(0)

/**
 *  @brief Random access method for queue data.
 *  @param[in] queue: queue handler
 *  @param[in] type: data type
 *  @param[in] i: index starting from queue header
 *  @return Reference to queue data
 */
#define rz_queue_at(queue, type, i)            (*(type *)rz_queue_data((queue), (i)))

#ifdef __cplusplus
}
#endif
