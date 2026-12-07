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

        {
            std::lock_guard<std::mutex> m_lg(m_queue_mutex);
            m_queue.Push(callable);
        } // scoped mutex released here

        m_cv.notify_one();
    }


    void ThreadPool::Impl::WorkerLoop() {

        while(true) {

            std::optional<std::function<void()>> task;
            { 
                // unique_lock because lock_guard does not have manual unlock() which cv.wait(() needs
                std::unique_lock<std::mutex> m_lock(m_queue_mutex);

                // sleep until cv.notify and queue is non empty 
                m_cv.wait(m_lock, [this]() {
                    return !m_queue.IsEmpty();
                });

                task = m_queue.Pop();

            } // scoped lock released here

            if (task && task.has_value()) {
                task.value()();
            } 
        }
    }

} // namespace cppLibraries
