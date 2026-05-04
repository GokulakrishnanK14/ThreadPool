A sample thread pool `ThreadScheduler.cpp` that demonstrates submitting various tasks to the thread pool and retrieving their results.

## File Structure

- `ThreadPool.h` / `ThreadPool.cpp` — Thread pool implementation
- `LockFreeQueue.h` — Lock-free queue for task management
- `ThreadScheduler.cpp` — Example client code and demo

## Notes

- The lock-free queue uses CAS but does **not** implement ABA protection (see code comments for details).

