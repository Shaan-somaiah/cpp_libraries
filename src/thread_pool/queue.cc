#include "queue.h"
#include <functional>

namespace cppLibraries {
    void Queue::Push(std::function<void()> task) {
        m_queue.PushBack(task);
    }

    std::optional<std::function<void()>> Queue::Pop() {
        return m_queue.PopFront();
    }

} // namespace cppLibraries
