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

        {
            std::lock_guard<std::mutex> m_lg(m_queue_mutex);
            m_is_stopping = true;
        } // scoped lock released here

        // notify all workers to wake up , otherwise destructor will be blocked on each sleeping thread
        m_cv.notify_all();

        for (auto& worker: m_workers) {
            if(worker.joinable()) {
                worker.join();
            }
        }   
    }

    void ThreadPool::Impl::Add(std::function<void()> callable) {

        {
            std::lock_guard<std::mutex> m_lg(m_queue_mutex);

            // How to notify the caller that their Add has failed and the threadpool is shutting down?
            if(m_is_stopping) {
                return;
            }

            m_queue.Push(callable);
        } // scoped lock released here

        m_cv.notify_one();
    }


    void ThreadPool::Impl::WorkerLoop() {

        while(true) {

            std::optional<std::function<void()>> task;
            { 
                // unique_lock because lock_guard does not have manual unlock() which cv.wait(() needs
                std::unique_lock<std::mutex> m_lock(m_queue_mutex);

                // work only if queue is non empty or if threadpool is shutting down
                m_cv.wait(m_lock, [this]() {
                    return m_is_stopping || !m_queue.IsEmpty();
                });

                // exit condition for worker thread to join back to main thread
                if (m_is_stopping && m_queue.IsEmpty()) {
                    return;
                }

                task = m_queue.Pop();

            } // scoped lock released here

            if (task && task.has_value()) {
                task.value()();
            } 
        }
    }

} // namespace cppLibraries
