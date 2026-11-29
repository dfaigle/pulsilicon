#pragma once
#include <vector>
#include <cstddef>

class SignalBuffer {
public:
    explicit SignalBuffer(size_t max_size);

    void push(float x, float y);
    const float* xs() const;
    const float* ys() const;
    int size() const;

private:
    std::vector<float> m_xs;
    std::vector<float> m_ys;
    size_t m_max_size;
};
