// Thread-Safe Connection Pool Manager - PoolManager class implementation
#include "PoolManager.h"
#include <iostream>

PoolManager::PoolManager(int count) : maxConnections(count) {
    // Initialize OS synchronization primitives
    pthread_mutex_init(&lock, NULL);
    sem_init(&poolSemaphore, 0, count); // Set semaphore count to initial pool size

    // Bootstrapping: Populate the queue with warm connections
    for (int i = 1; i <= count; ++i) {
        pool.push(new Connection(i));
    }
}

PoolManager::~PoolManager() {
    pthread_mutex_lock(&lock);
    while (!pool.empty()) {
        delete pool.front();
        pool.pop();
    }
    pthread_mutex_unlock(&lock);

    // Completely destroy synchronization objects to prevent memory resource leaks
    pthread_mutex_destroy(&lock);
    sem_destroy(&poolSemaphore);
}

Connection* PoolManager::acquire(int threadId) {
    // Log intent before blocking to show OS state transitions clearly
    std::cout << "[OS Primitive] Thread " << threadId << " calling sem_wait()...\n";
    
    // Check counting semaphore. If pool is 0, the OS puts this thread to sleep
    sem_wait(&poolSemaphore); 

    // Lock the critical section before modifying the internal std::queue pointers
    pthread_mutex_lock(&lock); 
    
    Connection* conn = pool.front();
    pool.pop();
    
    pthread_mutex_unlock(&lock); // Unlock instantly so other threads can enter
    return conn;
}

void PoolManager::release(Connection* conn, int threadId) {
    // Log return action showing explicit connection tracking
    std::cout << "[OS Primitive] Thread " << threadId << " returning Connection " << conn->getId() << " via sem_post()...\n";
    
    // Lock critical section to safely return the connection back to the queue
    pthread_mutex_lock(&lock);
    pool.push(conn);
    pthread_mutex_unlock(&lock);

    // Post to semaphore: Increments count and signals the OS to wake up a sleeping thread
    sem_post(&poolSemaphore); 
}
