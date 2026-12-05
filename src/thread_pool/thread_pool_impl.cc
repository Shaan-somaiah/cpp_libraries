#include "thread_pool_impl.h"
#include "cppLibraries/thread_pool/thread_pool.h"
#include "queue.h"

#include <cstddef>
#include <functional>

namespace cppLibraries {

    ThreadPool::Impl::Impl(size_t worker_count) :
        m_worker_count(worker_count)
    {

    }

    void ThreadPool::Impl::Add(std::function<void()> callable) {

        m_queue.Push(callable);
    }

    void ThreadPool::Impl::WorkerLoop() {

        while(m_queue.GetLength() != 0) {
            auto task = m_queue.Pop();

            if (task) {
                auto poped_task = task.value();
                poped_task();
            } 
        }
    }

    void ThreadPool::Impl::TestExec() {

        auto task = m_queue.Pop();

        if (task) {
            auto poped_task = task.value();

            poped_task();
        }

    }

} // namespace cppLibraries
