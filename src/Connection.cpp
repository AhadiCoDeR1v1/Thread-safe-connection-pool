// Thread-Safe Connection Pool Manager - Connection class implementation
#include "Connection.h"
#include <iostream>
#include <unistd.h> // Required for usleep to simulate latency

Connection::Connection(int id) : id(id) {}

int Connection::getId() const {
    return id;
}

void Connection::executeQuery(int threadId) {
    std::cout << "[Thread " << threadId << "] Executing query on Connection ID: " << id << "...\n";
    // Introduce a 100ms sleep delay to simulate real database work
    usleep(100000); 
    std::cout << "[Thread " << threadId << "] Finished query on Connection ID: " << id << ".\n";
}
