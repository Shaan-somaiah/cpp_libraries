#ifndef CPP_LIBRARIES_THREAD_POOL_QUEUE_H
#define CPP_LIBRARIES_THREAD_POOL_QUEUE_H

#include <optional>
#include <functional>
#include <mutex>
#include <cppLibraries/data_structures/double_linked_list.h>

namespace cppLibraries {

    // Each thread waits on Queue, contains Work
    class Queue {

        public:
            // copy for now, will look into std::move later
            void Push(std::function<void()> task);
            std::optional<std::function<void()>> Pop();

            size_t GetLength();

        private:
            // My DoubleLinkedList is not thread safe, use mutex's where required
            dataStructure::DoubleLinkedList<std::function<void()>> m_queue;
            std::mutex m_queue_mutex;
    };

} // namespace cppLibraries

#endif // CPP_LIBRARIES_THREAD_POOL_QUEUE_H
