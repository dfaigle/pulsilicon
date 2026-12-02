#include <cmath>

#include "imgui.h"
#include "implot.h"
#include "app_window.h"
#include "signal_buffer.h"

int main()
{
    AppWindow window(640, 480, "My GUI");
    SignalBuffer signalBuffer(1000);

    while (!window.should_close())
    {
        window.begin_frame();

        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::Begin("pulsicon", nullptr,
            ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
        ImGui::PopStyleVar(2);

        float t = static_cast<float>(glfwGetTime());
        float current = std::sin(t);
        signalBuffer.push(t, current);

        ImGui::Button("Hello!");
        if (ImPlot::BeginPlot("Squares")) {
            ImPlot::SetupAxisLimits(ImAxis_X1, t - 10.00, t + 0.1, ImPlotCond_Always);
            ImPlot::SetupAxisLimits(ImAxis_Y1, -1.1, 1.1, ImPlotCond_Always);
            ImPlot::PlotLine("sin", signalBuffer.xs(), signalBuffer.ys(), signalBuffer.size());
            ImPlot::EndPlot();
        }
        ImGui::Text("Current value: %.3f", current);

        ImGui::End();

        window.end_frame();
    }
}
