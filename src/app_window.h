#pragma once
#include <GLFW/glfw3.h>

class AppWindow {
public:
    AppWindow(int width, int height, const char* title);
    ~AppWindow();

    bool should_close() const;
    void begin_frame();
    void end_frame();

private:
    GLFWwindow* m_window;
};