// Thread-Safe Connection Pool Manager Simulation
#include "PoolManager.h"
#include <iostream>
#include <pthread.h>
#include <vector>
#include <unistd.h>

struct ThreadData {
    int threadId;
    PoolManager* pool;
};

void* worker(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int tid = data->threadId;
    PoolManager* pool = data->pool;

    std::cout << "[Thread " << tid << "] Attempting to acquire a connection...\n";
    Connection* conn = pool->acquire(tid);
    
    std::cout << "[Thread " << tid << "] SUCCESS: Secured Connection ID: " << conn->getId() << "\n";
    
    // Execute simulated query task
    conn->executeQuery(tid);

    std::cout << "[Thread " << tid << "] Releasing Connection ID: " << conn->getId() << " back to pool.\n";
    pool->release(conn, tid);

    delete data;
    pthread_exit(NULL);
}

int main() {
    const int POOL_SIZE = 3;   // Only 3 connections in existence
    const int NUM_THREADS = 8; // 8 threads fighting for them concurrently

    std::cout << "=== INITIALIZING THREAD-SAFE CONNECTION POOL MANAGER ===\n";
    std::cout << "Pool Size: " << POOL_SIZE << " | Concurrent Worker Threads: " << NUM_THREADS << "\n\n";

    PoolManager pool(POOL_SIZE);
    pthread_t threads[NUM_THREADS];

    // Concurrently spin up 8 worker threads
    for (int i = 0; i < NUM_THREADS; ++i) {
        ThreadData* data = new ThreadData{i + 1, &pool};
        pthread_create(&threads[i], NULL, worker, (void*)data);
    }

    // Join all threads back into the primary application thread context
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }

    std::cout << "\n=== SIMULATION COMPLETE: All threads handled safely without race conditions. ===\n";
    return 0;
}
