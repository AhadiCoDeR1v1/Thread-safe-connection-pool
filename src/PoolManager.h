// Thread-Safe Connection Pool Manager - PoolManager class
#ifndef POOLMANAGER_H
#define POOLMANAGER_H

#include "Connection.h"
#include <queue>
#include <pthread.h>
#include <semaphore.h>

class PoolManager {
private:
    std::queue<Connection*> pool; // Shared queue resource
    pthread_mutex_t lock;         // Mutex for critical section safety
    sem_t poolSemaphore;          // Counting semaphore for resource throttling
    int maxConnections;

public:
    PoolManager(int count);
    ~PoolManager();
    Connection* acquire(int threadId);
    void release(Connection* conn, int threadId);
};

#endif
