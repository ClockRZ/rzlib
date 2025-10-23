/*********************************************************************************************************
 *  ------------------------------------------------------------------------------------------------------
 *  file description
 *  ------------------------------------------------------------------------------------------------------
 *         @file  vector.h
 *         @unit  vector
 *        @brief  This is a C language vector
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

/* vector type definition, hiding structural members, not for external use */
typedef struct rz_vector_t rz_vector_t;

/**
 *  @brief create a vector.
 *  @param[in] dsize: size of vector data
 *  @param[in] size: capacity of vector
 *  @return vector handler or NULL fail
 */
rz_vector_t *rz_vector_create(int dsize, int size);

/**
 *  @brief delete a vector.
 *  @param[in] vector: vector handler
 *  @return none
 */
void rz_vector_delete(rz_vector_t *vector);

/**
 *  @brief get data address of vector.
 *  @param[in] vector: vector handler
 *  @param[in] index: index
 *  @return address of vector data or NULL fail
 */
void* rz_vector_data(rz_vector_t *vector, int index);

/**
 *  @brief get the size of vector.
 *  @param[in] vector: vector handler
 *  @return the size of vector
 */
int rz_vector_size(rz_vector_t *vector);

/**
 *  @brief get the capacity of vector.
 *  @param[in] vector: vector handler
 *  @return the capacity of vector
 */
int rz_vector_capacity(rz_vector_t *vector);

/**
 *  @brief resize vector.
 *  @param[in] vector: vector handler
 *  @param[in] size: new size
 *  @return 1 success or 0 fail
 */
int rz_vector_resize(rz_vector_t *vector, int size);

/**
 *  @brief insert data to vector.
 *  @param[in] vector: vector handler
 *  @param[in] index: index
 *  @param[in] data: array of data, if data is NULL, it is to insert a new space without assigning a value
 *  @param[in] num: number of data
 *  @return 1 success or 0 fail
 */
int rz_vector_insert(rz_vector_t *vector, int index, void* data, int num);

/**
 *  @brief erase data from vector.
 *  @param[in] vector: vector handler
 *  @param[in] index: index
 *  @param[in] num: number of erase, max count
 *  @return the number of actual erasures
 */
int rz_vector_erase(rz_vector_t *vector, int index, int num);

/**
 *  @brief A simple method for `rz_vector_create`.
 *  @param[in] type: data type
 *  @return vector handler or NULL fail
 */
#define rz_vector(type, size)               rz_vector_create(sizeof(type), size)

/**
 *  @brief A simple method for `rz_vector_delete`.
 *  @param[in] vector: vector handler
 *  @return none
 */
#define _rz_vector(vector)                   do{rz_vector_delete(vector);(vector)=NULL;}while(0)

/**
 *  @brief push data into the vector from the front.
 *  @param[in] vector: address of vector
 *  @param[in] data: the address of data
 *  @return address of vector data or NULL fail
 */
#define rz_vector_push_front(vector, data)     rz_vector_insert((vector), 0, (data), 1)

/**
 *  @brief push data into the vector from the back.
 *  @param[in] vector: address of vector
 *  @param[in] data: the address of data
 *  @return address of vector data or NULL fail
 */
#define rz_vector_push_back(vector, data)      rz_vector_insert((vector), vector_size(vector), (data), 1)

/**
 *  @brief pop data from the vector from the front.
 *  @param[in] vector: address of vector
 *  @param[out] data: the address of data
 *  @return 1 success or 0 fail
 */
#define rz_vector_pop_front(vector)            rz_vector_erase((vector), 0, 1)

/**
 *  @brief pop data from the vector from the back.
 *  @param[in] vector: address of vector
 *  @param[out] data: the address of data
 *  @return 1 success or 0 fail
 */
#define rz_vector_pop_back(vector)             rz_vector_erase((vector), vector_size(vector)-1, 1)

/**
 *  @brief clear vector.
 *  @param[in] vector: address of vector
 *  @return vector size
 */
#define rz_vector_clear(vector)                rz_vector_resize((vector), 0)

/**
 *  @brief Random access method for vector data.
 *  @param[in] vector: vector handler
 *  @param[in] type: data type
 *  @param[in] i: index starting from vector header
 *  @return Reference to vector data
 */
#define rz_vector_at(vector, type, i)          (*(type *)rz_vector_data((vector), (i)))

/**
 *  @brief Using vector as array.
 *  @param[in] vector: vector handler
 *  @param[in] type: data type
 *  @return The array address where the vector actually stores data
 */
#define rz_vector_to_array(vector, type)                   ((type *)rz_vector_data((vector), 0))

#ifdef __cplusplus
}
#endif