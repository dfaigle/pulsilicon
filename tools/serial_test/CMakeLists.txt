cmake_minimum_required(VERSION 3.20)
project(pulsicon LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# --- Asio (standalone, header-only): serial ports and networking ----------
FetchContent_Declare(
    asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG        asio-1-30-2
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(asio)

add_library(asio INTERFACE)
target_include_directories(asio INTERFACE ${asio_SOURCE_DIR}/asio/include)
target_compile_definitions(asio INTERFACE ASIO_STANDALONE)

if(WIN32)
    target_compile_definitions(asio INTERFACE _WIN32_WINNT=0x0A00)  # Windows 10+
    target_link_libraries(asio INTERFACE ws2_32)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(asio INTERFACE Threads::Threads)
endif()

# --- Serial test program --------------------------------------------------
add_executable(serial_test src/serial_test.cpp)
target_link_libraries(serial_test PRIVATE asio)