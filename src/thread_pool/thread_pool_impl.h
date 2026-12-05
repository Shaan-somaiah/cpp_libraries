#ifndef CPP_LIBRARIES_THREAD_POOL_IMPL_H
#define CPP_LIBRARIES_THREAD_POOL_IMPL_H

#include "cppLibraries/thread_pool/thread_pool.h"
#include "queue.h"
#include <vector>
#include <thread>
#include <cstddef>
#include <functional>

namespace cppLibraries {

    class ThreadPool::Impl {

        private:
            size_t m_worker_count = 0;
            
            Queue m_queue;
        
            // queue is not guarded by mutex for now
            // Todo: Guard concurrect access to queue
            std::vector<std::thread> m_workers;


        public:
            Impl(size_t worker_count);
            ~Impl();

            void Add(std::function<void()> callable);

            void WorkerLoop();
    };

} // namespace cppLibraries

#endif // CPP_LIBRARIES_THREAD_POOL_IMPL_H
