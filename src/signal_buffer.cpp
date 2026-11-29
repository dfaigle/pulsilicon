#include "signal_buffer.h"

SignalBuffer::SignalBuffer(size_t max_size) : m_max_size(max_size) {}

void SignalBuffer::push(float x, float y) {
    m_xs.push_back(x);
    m_ys.push_back(y);
    if (m_xs.size() > m_max_size) {
        m_xs.erase(m_xs.begin());
        m_ys.erase(m_ys.begin());
    }
}

const float* SignalBuffer::xs() const {
    return m_xs.data();
}

const float* SignalBuffer::ys() const {
    return m_ys.data();
}

int SignalBuffer::size() const {
    return static_cast<int>(m_xs.size());
}
