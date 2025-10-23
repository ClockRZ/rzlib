/*********************************************************************************************************
 *  ------------------------------------------------------------------------------------------------------
 *  file description
 *  ------------------------------------------------------------------------------------------------------
 *         @file  valloc.h
 *         @unit  valloc
 *        @brief  Test how much space is allocated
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

/* These methods are generally not directly called, but use versions that are reinstalled through macro definitions */

void* rz_mem_malloc(size_t size, char *file, int line);
void* rz_mem_calloc(size_t num, size_t size, char *file, int line);
void rz_mem_free(void* block);
void* rz_mem_realloc(void* block, size_t size, char *file, int line);

/* Statistics on memory usage */

/**
 *  @brief List memory blocks that have been allocated but not yet free
 *         This method will provide a detailed list of memory block addresses and sizes, and indicate which file and line to allocate them in
 *  @return none
 */
void rz_mem_check_unfree(void);

/**
 *  @brief Count how many blocks of memory are currently allocated
 *  @return count of memory
 */
int rz_mem_check_count(void);

/**
 *  @brief Count how much memory is currently allocated and used in total
 *  @return total size of memory
 */
int rz_mem_check_used(void);

/* These memory APIs, named the same as those provided by stdlib, 
 * are intended to replace the method of Valloc in stdlib to track memory usage.
 * 
 * When using, simply include the `valloc.h` header file after `stdlib.h`, 
 * and the API of `stdlib.h` will be replaced by the API of `valloc.h`
 * Without the need for large-scale function replacement.
 */

#if 1
#define malloc(s)                           rz_mem_malloc(s, __FILE__, __LINE__)
#define calloc(n, s)                        rz_mem_calloc(n, s, __FILE__, __LINE__)
#define free(b)                             rz_mem_free(b)
#define realloc(b, s)                       rz_mem_realloc(b, s, __FILE__, __LINE__)
#endif

#ifdef __cplusplus
}
#endif
