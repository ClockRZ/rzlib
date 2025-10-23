#include "rz_event.h"
#include "pthread.h"

#include "rz_time.h"
#include "rz_mem.h"
#include <stdio.h>

pthread_mutex_t publisher_mutex;
pthread_mutex_t subscriber_mutex;

void cb_event_handle(int publisher_id, void *data, int event_id, int subscriber_id)
{
    /*
    printf("bus publisher_id : %d, subscriber_id: %d,  event_id: %d\n",
            publisher_id, subscriber_id,  event_id);
            */
}
void lock_publisher(bool lock)
{
    if (lock)
        pthread_mutex_lock(&publisher_mutex);
    else
        pthread_mutex_unlock(&publisher_mutex);
}
void lock_subscriber(bool lock)
{
    if (lock)
        pthread_mutex_lock(&subscriber_mutex);
    else
        pthread_mutex_unlock(&subscriber_mutex);
}

void test_event(int num)
{
    printf("*********************test event, data size: %d\n", num);
    rz_event_bus_t *bus = rz_event_init(lock_publisher, lock_subscriber);

    rz_time_t rz_time;

    rz_time_start(&rz_time);
    for (int i=1; i<=num; i++)
    {
        rz_event_subscribe(bus, 100000+i, cb_event_handle, i);
    }
    rz_time_end(&rz_time);
    printf("subscribe time: ");
    rz_time_print(&rz_time);

    rz_time_start(&rz_time);
    for (int i=1; i<=num; i++)
    {
        rz_event_publish(bus, 200000+i, NULL, 0, i);
    }
    rz_time_end(&rz_time);
    printf("publish time: ");
    rz_time_print(&rz_time);

    rz_time_start(&rz_time);
    for (int i=1; i<=num; i++)
    {
        rz_event_loop(bus);
    }
    rz_time_end(&rz_time);
    printf("event loop time: ");
    rz_time_print(&rz_time);

    print_subscriber_num(bus);

    rz_time_start(&rz_time);
    for (int i=1; i<=num; i++)
    {
        rz_event_unsubscribe(bus, 100000+i, i);
    }
    rz_time_end(&rz_time);
    printf("subscribe time: ");
    rz_time_print(&rz_time);

    print_subscriber_num(bus);

    rz_event_deinit(&bus);

    rz_mem_check_unfree();
}

void test1()
{
    rz_event_bus_t *bus = rz_event_init(lock_publisher, lock_subscriber);

    rz_event_subscribe(bus, 1001, cb_event_handle, 1);
    rz_event_subscribe(bus, 1002, cb_event_handle, 1);
    rz_event_subscribe(bus, 1003, cb_event_handle, 1);
    rz_event_subscribe(bus, 1004, cb_event_handle, 2);

    rz_event_publish(bus, 2001, NULL, 0, 1);
    rz_event_publish(bus, 2002, NULL, 0, 2);

    rz_event_loop(bus);
    rz_event_loop(bus);

    print_subscriber_num(bus);

    rz_event_unsubscribe(bus, 1004, 2);

    print_subscriber_num(bus);

    rz_event_unsubscribe(bus, 1001, 1);
    rz_event_unsubscribe(bus, 1002, 1);
    rz_event_unsubscribe(bus, 1003, 1);

    print_subscriber_num(bus);

    rz_mem_check_unfree();
    rz_event_deinit(&bus);

    rz_mem_check_unfree();
}
int main()
{
    printf("test\n");
    //test1();
    test_event(10);
    test_event(100);
    test_event(1000);
    test_event(10000);
    test_event(100000);
    return 0;
}

