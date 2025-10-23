/*********************************************************************************************************
 *  ------------------------------------------------------------------------------------------------------
 *  file description
 *  ------------------------------------------------------------------------------------------------------
 *         @file  set.h
 *         @unit  set
 *        @brief  This is a general-purpose C language set module, with common data structure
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

/* nmap type definition, hiding structural members, not for external use */

typedef struct rz_nmap_t rz_nmap_t;

/**
 *  @brief create nmap
 *  @param[in] dsize: size of nmap data
 *  @return nmap handler or NULL: fail
 */
rz_nmap_t *rz_nmap_create(int dsize);

/**
 *  @brief delete nmap
 *  @param[in] nmap: nmap handler
 *  @return none
 */
void rz_nmap_delete(rz_nmap_t *nmap);

/**
 *  @brief insert data to nmap.
 *  @param[in] nmap: nmap handler
 *  @param[in] key: key
 *  @param[in] data: address of data
 *  @return address of nmap data or NULL fail
 */
void* rz_nmap_insert(rz_nmap_t *nmap, int key, void* data);

/**
 *  @brief erase data from nmap.
 *  @param[in] nmap: nmap handler
 *  @param[in] key: key
 *  @return 1 success or 0 fail
 */
int rz_nmap_erase(rz_nmap_t *nmap, int key);

/**
 *  @brief clear all nodes under the nmap
 *  @param[in] nmap: nmap handler
 *  @return none
 */
void rz_nmap_clear(rz_nmap_t *nmap);

/**
 *  @brief get the size of nmap
 *  @param[in] nmap: nmap handler
 *  @return size of nmap
 */
int rz_nmap_size(rz_nmap_t *nmap);

/**
 *  @brief get the data size of nmap.
 *  @param[in] nmap: nmap handler
 *  @return data size of nmap
 */
int rz_nmap_dsize(rz_nmap_t *nmap);

/**
 *  @brief find key from nmap
 *  @param[in] nmap: nmap handler
 *  @param[in] key: key
 *  @return 1 success or 0 fail
 */
int rz_nmap_find(rz_nmap_t *nmap, int key);

/**
 *  @brief get the address of item data from nmap
 *  @param[in] nmap: nmap handler
 *  @param[in] key: key
 *  @return address of nmap data or rz_nmap_error(): fail
 */
void* rz_nmap_data(rz_nmap_t *nmap, int key);

/**
 *  @brief error return value
 *  @param[in] nmap: nmap handler
 *  @return error pointer
 */
void* rz_nmap_error(rz_nmap_t *nmap);

typedef void(*rz_nmap_data_cb)(void *data);
/**
 *  @brief traverse map
 *  @param[in] nmap: nmap handler
 *  @return none
 */
void rz_nmap_traverse_invoke(rz_nmap_t *nmap, rz_nmap_data_cb data_cb);

/**
 *  @brief iterate init at tail
 *  @param[in] nmap: nmap handler
 *  @param[in] orgin: RZ_NMAP_HEAD or RZ_NMAP_TAIL
 *  @return none
 */
void rz_nmap_it_init(rz_nmap_t *nmap, int orgin);

/**
 *  @brief iterate get
 *  @param[in] nmap: nmap handler
 *  @param[out] out_key: out key
 *  @return address of nmap iterator data
 */
void* rz_nmap_it_get(rz_nmap_t *nmap, int *out_key);

/**
 *  @brief A simple method for `rz_nmap_create`
 *  @param[in] type: data type
 *  @return nmap handler or NULL: fail
 */
#define rz_nmap(type)                           rz_nmap_create(sizeof(type))

/**
 *  @brief A simple method for `rz_nmap_delete`.
 *  @param[in] nmap: nmap handler
 *  @return none
 */
#define _rz_nmap(nmap)                           do{rz_nmap_delete(nmap);(nmap)=NULL;}while(0)

/**
 *  @brief Random access method for nmap data.
 *  @param[in] nmap: nmap handler
 *  @param[in] type: data type
 *  @param[in] i: key starting from nmap header
 *  @return Reference to nmap data
 */
#define rz_nmap_at(nmap, type, key)                (*(type *)rz_nmap_data((nmap), (key)))

#define RZ_NMAP_HEAD                            0
#define RZ_NMAP_TAIL                            1

#ifdef __cplusplus
}
#endif
