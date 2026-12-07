#include "queue.h"
#include <mutex>
#include <functional>

namespace cppLibraries {
    void Queue::Push(std::function<void()> task) {
        m_queue.PushBack(task);
    }

    std::optional<std::function<void()>> Queue::Pop() {
        return m_queue.PopFront();
    }

    size_t Queue::GetLength() {
        return m_queue.GetLength();
    }

    bool Queue::IsEmpty() {
        return (m_queue.GetLength() == 0);
    }

} // namespace cppLibraries
