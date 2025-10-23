/**
 * @file rz_event.c
 * @author your name (you@domain.com)
 * @brief pub and sub communication mode
 * @version 0.1
 * @date 2023-05-28
 * 
 * @copyright Copyright (c) 2023
 * 
 */

#include "rz_event.h"

#include "rz_list.h"
#include "rz_mem.h"
#include "rz_nmap.h"

/* 订阅事件节点 */
typedef struct subscriber_node_t
{
    int                 subscriber_id;
    rz_event_handle     func;
    int                 event_id;
}subscriber_node_t;

/* 发布事件节点 */ 
typedef struct publish_node_t
{
    int                 publisher_id;
    void                *data; //内部会拷贝一份，并自动释放
    int                 event_id;
}publish_node_t;

struct rz_event_bus_t
{
    rz_event_lock_fun       subscriber_lock;
    rz_event_lock_fun       publish_lock;
    rz_nmap_t               *subscriber_map;
    rz_list_t               *publish_list;
    volatile int            exit_flg;
};

static void rz_event_invoke_lock(rz_event_lock_fun lock_fun, bool is_lock)
{
    if(lock_fun)
       lock_fun(is_lock);
}

void print_subscriber_num(rz_event_bus_t *event_bus)
{
    printf("subscriber num: %d\n", rz_nmap_size(event_bus->subscriber_map));
}

int rz_event_loop(rz_event_bus_t *event_bus)
{ 
    if(event_bus == NULL)
    {
       printf("event_bus is null\n"); 
       return -1;
    }

    if (!event_bus->exit_flg)
    {
        publish_node_t cur = {0};

        //find front valid publish event
        rz_event_invoke_lock(event_bus->publish_lock, true);

        rz_list_t *list = event_bus->publish_list;
        if (rz_list_size(list)>0)
        {
            cur = rz_list_at(list, publish_node_t, 0);
            rz_list_pop_front(list);
            // slower from back to front
            //cur = rz_list_at(list, publish_node_t, rz_list_size(list)-1);
            //rz_list_pop_back(list);
        }
        else
        {
            rz_event_invoke_lock(event_bus->publish_lock, false);
            return 0;
        }

        rz_event_invoke_lock(event_bus->publish_lock, false);
        
        if (cur.publisher_id <= 0) 
            return 0;
        
        rz_event_invoke_lock(event_bus->subscriber_lock, true);

        rz_nmap_t *nmap = event_bus->subscriber_map;
        if (rz_nmap_find(nmap, cur.event_id))
        {
            //printf("event loop, find event_id %d.\n", cur.event_id);
            rz_list_t *subscriber_list = *(rz_list_t **)rz_nmap_data(nmap, cur.event_id);
            //printf("event loop, get subscriber_list %p\n", subscriber_list);
            // traverse the subscriber list and invoke the event callback.
            for (int i=0; i<rz_list_size(subscriber_list); i++)
            {
                subscriber_node_t *node = rz_list_data(subscriber_list, i);
                //printf("event loop, func subscriber id: %d.\n", node->subscriber_id);
                node->func(cur.publisher_id, cur.data, cur.event_id, node->subscriber_id);
            }
        }

        rz_event_invoke_lock(event_bus->subscriber_lock, false);

        if(cur.data)
            free(cur.data);
    }
    return 0;
}


rz_event_bus_t *rz_event_init(rz_event_lock_fun subscriber_lock, rz_event_lock_fun publish_lock)
{
    rz_event_bus_t *event_bus = (rz_event_bus_t *)malloc(sizeof(rz_event_bus_t));
    if(event_bus == NULL)
    {
        printf("hanlde malloc fail\n");
        return NULL;
    }

    event_bus->exit_flg = 0;
    
    event_bus->subscriber_map = rz_nmap(rz_list_t **);

    event_bus->publish_list = rz_list(publish_node_t);

    event_bus->subscriber_lock = subscriber_lock;
    event_bus->publish_lock = publish_lock;
    
    return event_bus;
}


static void free_subscriber_list(void *data)
{
    if (!data) return;
    rz_list_t *list = *(rz_list_t **)data;
    _rz_list(list);
}

void rz_event_deinit(rz_event_bus_t **handle)
{
    rz_event_bus_t *event_bus = *handle;

    if(event_bus == NULL)
    {
       printf("event_bus is null\n");
       return;
    }

    rz_event_invoke_lock(event_bus->subscriber_lock, true);
    // free "subscriber list" malloced in subscriber_map
    rz_nmap_traverse_invoke(event_bus->subscriber_map, free_subscriber_list);

    _rz_nmap(event_bus->subscriber_map);
    rz_event_invoke_lock(event_bus->subscriber_lock, false);


    rz_event_invoke_lock(event_bus->publish_lock, true);
    // free "data" malloced in publish_list node
    for (int i=0; i<rz_list_size(event_bus->publish_list); i++)
    {
        publish_node_t *node = rz_list_data(event_bus->publish_list, i);
        free(node->data);
    }
    _rz_list(event_bus->publish_list);
    rz_event_invoke_lock(event_bus->publish_lock, false);

    event_bus->exit_flg = 1;

    free(*handle);
    *handle = NULL;
    return;
}


int rz_event_subscribe(rz_event_bus_t *event_bus, int subscriber_id, rz_event_handle func, int event_id)
{
    if(event_bus == NULL || func == NULL || subscriber_id <= 0)
    {
       printf("event_bus|func is null, or subscriber_id is invalid.\n");
       return -1;
    }
    if (event_bus->subscriber_map == NULL)
    {
       printf("subscriber map is null.\n");
       return -1;
    }

    subscriber_node_t node;
    node.func = func;
    node.subscriber_id = subscriber_id;
    node.event_id = event_id;
    
    rz_event_invoke_lock(event_bus->subscriber_lock, true);
    rz_nmap_t *nmap = event_bus->subscriber_map;
    if (!rz_nmap_find(nmap, event_id))
    {
        // don't have the event_id and the subscriber list
        rz_list_t *subscriber_list = rz_list(subscriber_node_t);
        if (subscriber_list==NULL)
        {
            printf("new subscriber list in subscriber map failed.\n");
            rz_event_invoke_lock(event_bus->subscriber_lock, false);
            return -1;
        }
        //printf("create new subscriber list in subscriber map. %p\n",subscriber_list);
        rz_nmap_insert(nmap, event_id, &subscriber_list);
    }
    rz_list_t *list = *(rz_list_t **)rz_nmap_data(nmap, event_id);
    //printf("get subscriber_list %p\n",list);
    rz_list_push_back(list, &node);
    //printf("add subscriber id: %d, in event_id : %d\n", subscriber_id, event_id);

    rz_event_invoke_lock(event_bus->subscriber_lock, false);
    return 0;
}


int rz_event_unsubscribe(rz_event_bus_t *event_bus, int subscriber_id, int event_id)
{
    if(event_bus == NULL || subscriber_id <= 0 || event_id<=0)
    {
       printf("event_bus is null, or subscriber_id|event_id is invalid.\n");
       return -1;
    }
    if (event_bus->subscriber_map == NULL)
    {
       printf("subscriber map is null.\n");
       return -1;
    }
    
    rz_event_invoke_lock(event_bus->subscriber_lock, true);

    rz_nmap_t *nmap = event_bus->subscriber_map;
    // don't have the event_id and the subscriber list
    if (!rz_nmap_find(nmap, event_id))
    {
        printf("don't have the event_id %d, can't unsubscribe.\n", event_id);
        rz_event_invoke_lock(event_bus->subscriber_lock, false);
        return -1;
    }
    rz_list_t *list = *(rz_list_t **)rz_nmap_data(nmap, event_id);
    // find and erase the subscriber
    for (int i=0; i<rz_list_size(list); i++)
    {
        if (rz_list_at(list, subscriber_node_t, i).subscriber_id == subscriber_id)
        {
            rz_list_erase(list, i, 1);
            //printf("delete subscriber id: %d, in event_id : %d\n", subscriber_id, event_id);
            break;
        }
    }
    // destory the subscriber_list if size is 0
    if (rz_list_size(list)==0)
    {
        _rz_list(list);
        rz_nmap_erase(event_bus->subscriber_map, event_id);
    }

    rz_event_invoke_lock(event_bus->subscriber_lock, false);
    
    return 0;
}


int rz_event_publish(rz_event_bus_t *event_bus, int publisher_id, void *data, int datalen, int event_id)
{
    if(event_bus == NULL || publisher_id <= 0)
    {
       printf("event_bus|func is null, or publisher_id is invalid.\n");
       return -1;
    }
    if (event_bus->publish_list == NULL)
    {
       printf("publish list is null.\n");
       return -1;
    }

    publish_node_t node;
    node.publisher_id = publisher_id;
    node.event_id = event_id;

    if (datalen > 0)
    {
        node.data = malloc(datalen);
        if(node.data == NULL)
        {
            printf("node.data is malloc fail\n");
            return -1;
        }
        memcpy(node.data, data, datalen);
    }
    else
    {
        node.data = NULL;
    }

    rz_event_invoke_lock(event_bus->publish_lock, true);

    rz_list_t *list = event_bus->publish_list;
    rz_list_push_back(list, &node);

    rz_event_invoke_lock(event_bus->publish_lock, false);
    return 0;
} 

