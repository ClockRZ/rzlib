/**
 * @file rz_event.h
 * @author your name (you@domain.com)
 * @brief pub and sub communication mode
 * @version 0.1
 * @date 2023-05-28
 * 
 * @copyright Copyright (c) 2023
 * 
 */

#pragma once

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include "rz_list.h"
#include "rz_nmap.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef  void(*rz_event_handle)(int publisher_id, void *data, int event_id, int subscriber_id);
typedef  void(*rz_event_lock_fun)(bool lock);

typedef struct rz_event_bus_t rz_event_bus_t;

void print_subscriber_num(rz_event_bus_t *event_bus);

/**
 * @brief init msg center
 * 
 * @param subscriber_lock mutex lock func
 * @param publish_lock    mutex lock func
 * @return rz_event_bus_t* event_bus
 */
rz_event_bus_t *rz_event_init(rz_event_lock_fun subscriber_lock, rz_event_lock_fun publish_lock);

/**
 * @brief deinit event_bus and set it null
 * 
 * @param handle rz_event_bus_t **
 */
void rz_event_deinit(rz_event_bus_t **handle);

/**
 * @brief loop call this func, 
 * the shorter the interval, the faster the event execution
 * @param event_bus rz_event_bus_t *
 * @return int -1 error 0 success
 */
int rz_event_loop(rz_event_bus_t *event_bus);

/**
 * @brief Subscriber one event
 * 
 * @param event_bus 
 * @param subscriber_id subscriber id
 * @param func 
 * @param event_id only listen the event with the event_id,
 * @return int  -1 error 0 success
 */
int rz_event_subscribe(rz_event_bus_t *event_bus, int subscriber_id, rz_event_handle func, int event_id);

/**
 * @brief cancel listen one event
 * 
 * @param event_bus 
 * @param subscriber_id 
 * @return int  -1 error 0 success
 */
int rz_event_unsubscribe(rz_event_bus_t *event_bus, int subscriber_id, int event_id);

/**
 * @brief publish one event
 * 
 * @param event_bus 
 * @param publisher_id publisher id
 * @param data 
 * @param datalen 
 * @param event_id Event sender ID
 * @return int -1 error 0 success
 */
int rz_event_publish(rz_event_bus_t *event_bus, int publisher_id, void *data, int datalen, int event_id);

#ifdef __cplusplus
}
#endif

