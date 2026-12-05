#include "thread_pool_impl.h"
#include "cppLibraries/thread_pool/thread_pool.h"
#include "queue.h"
#include <thread>
#include <vector>
#include <cstddef>
#include <functional>

namespace cppLibraries {

    ThreadPool::Impl::Impl(size_t worker_count) :
        m_worker_count(worker_count)
    {
        m_workers.reserve(m_worker_count);

        for (size_t i = 0; i < m_worker_count; ++i) {
            m_workers.emplace_back([this]() {
            WorkerLoop();
        });
        }
    }

    ThreadPool::Impl::~Impl() {
        for (auto& worker: m_workers) {
            if(worker.joinable()) {
                worker.join();
            }
        }   
    }

    void ThreadPool::Impl::Add(std::function<void()> callable) {

        m_queue.Push(callable);
    }

    // Todo: this will never return and block destructor of ThreadPool::Impl at join()
    // For testing only, will look into conditional variables 
    void ThreadPool::Impl::WorkerLoop() {

        while(true) {
            auto task = m_queue.Pop();

            if (task) {
                auto poped_task = task.value();
                poped_task();
            } 
        }
    }

} // namespace cppLibraries
