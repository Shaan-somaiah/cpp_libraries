#ifndef CPP_LIBRARIES_THREAD_POOL_IMPL_H
#define CPP_LIBRARIES_THREAD_POOL_IMPL_H

#include "cppLibraries/thread_pool/thread_pool.h"
#include "queue.h"
#include <vector>
#include <thread>
#include <cstddef>
#include <mutex>
#include <condition_variable>
#include <functional>

namespace cppLibraries {

    class ThreadPool::Impl {

        private:
            size_t m_worker_count = 0;
            
            bool m_is_stopping = false;

            // Queue is not thread safe
            Queue m_queue;
            std::mutex m_queue_mutex;
            
            std::condition_variable m_cv;

            std::vector<std::thread> m_workers;


        public:
            Impl(size_t worker_count);
            ~Impl();

            void Add(std::function<void()> callable);

            void WorkerLoop();
    };

} // namespace cppLibraries

#endif // CPP_LIBRARIES_THREAD_POOL_IMPL_H
