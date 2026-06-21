# Thread-Safe Connection Pool Manager

A high-performance, thread-safe Connection Pool Manager implemented in C++17. This project simulates a concurrent multi-threaded environment where multiple worker threads compete to acquire, use, and release a limited set of shared connection resources safely without causing race conditions or deadlocks.

## Features

- **Resource Throttling**: Limits the number of active concurrent connections using POSIX counting semaphores (`sem_t`). If the pool is fully checked out, requesting threads are put to sleep by the operating system until a resource is returned.
- **Mutex Synchronization**: Protects the shared connection queue (`std::queue`) critical section using POSIX mutexes (`pthread_mutex_t`) to prevent race conditions during enqueue and dequeue operations.
- **Simulated Latency**: Simulates database query execution latency via thread sleeping, demonstrating concurrent resource utilization.
- **Clean Memory Management**: Ensures all dynamically allocated connections and OS synchronization primitives (mutexes, semaphores) are cleaned up on shutdown to prevent memory leaks.

## Architecture

The project consists of three core components:

1. **`Connection`**: Represents an individual connection resource containing a unique identifier and a method (`executeQuery`) to run simulated queries.
2. **`PoolManager`**: Manages the collection of `Connection` objects. It exposes thread-safe `acquire()` and `release()` interfaces using semaphores and mutex locks.
3. **`main`**: Sets up the simulation, initializing a pool of a fixed size (e.g., 3 connections) and spinning up a larger number of concurrent threads (e.g., 8 threads) to demonstrate throttling.

## File Structure

```
├── Makefile           # Build automation configuration
├── README.md          # Project documentation
├── .gitignore         # Version control exclusion rules
└── src/
    ├── Connection.cpp # Connection implementation
    ├── Connection.h   # Connection declaration
    ├── PoolManager.cpp# Pool manager implementation
    ├── PoolManager.h  # Pool manager declaration
    └── main.cpp       # Main simulation entry point
```

## Getting Started

### Prerequisites

- **OS**: Linux or macOS (POSIX-compliant environment)
- **Compiler**: GCC/G++ supporting standard C++17
- **Library**: `pthread` (POSIX Threads Library)

### Building the Project

Open your terminal at the project root directory and run:

```bash
make
```

This will compile the source files and produce the `pool_manager` executable.

### Running the Simulation

Execute the simulation binary:

```bash
./pool_manager
```

### Cleaning Build Files

To remove object files and the compiled binary, run:

```bash
make clean
```

## Example Output

When you run the simulation, you should see output similar to this:

```text
=== INITIALIZING THREAD-SAFE CONNECTION POOL MANAGER ===
Pool Size: 3 | Concurrent Worker Threads: 8

[OS Primitive] Thread 1 calling sem_wait()...
[OS Primitive] Thread 2 calling sem_wait()...
[OS Primitive] Thread 3 calling sem_wait()...
[OS Primitive] Thread 4 calling sem_wait()...
[Thread 1] Attempting to acquire a connection...
[Thread 2] Attempting to acquire a connection...
[Thread 3] Attempting to acquire a connection...
[Thread 4] Attempting to acquire a connection...
[Thread 1] SUCCESS: Secured Connection ID: 1
[Thread 2] SUCCESS: Secured Connection ID: 2
[Thread 3] SUCCESS: Secured Connection ID: 3
[Thread 1] Executing query on Connection ID: 1...
[Thread 2] Executing query on Connection ID: 2...
...
[Thread 1] Finished query on Connection ID: 1.
[Thread 1] Releasing Connection ID: 1 back to pool.
[OS Primitive] Thread 1 returning Connection 1 via sem_post()...
[Thread 4] SUCCESS: Secured Connection ID: 1
[Thread 4] Executing query on Connection ID: 1...
...
=== SIMULATION COMPLETE: All threads handled safely without race conditions. ===
```
