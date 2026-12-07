#include "queue.h"
#include <mutex>
#include <functional>

namespace cppLibraries {
    void Queue::Push(std::function<void()> task) {

        std::lock_guard<std::mutex> m_lock_guard(m_queue_mutex);
        m_queue.PushBack(task);
    }

    std::optional<std::function<void()>> Queue::Pop() {

        // scoped lock guard because we cannot call mutex.unlock() after return and will deadlock
        std::lock_guard<std::mutex> m_lock_guard(m_queue_mutex);
        return m_queue.PopFront();
    }

    size_t Queue::GetLength() {

        std::lock_guard<std::mutex> m_lock_guard(m_queue_mutex);
        return m_queue.GetLength();
    }

} // namespace cppLibraries
