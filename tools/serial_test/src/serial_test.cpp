// serial_test: open a serial port and print every complete line it receives.
//
// Usage:
//   serial_test COM3                 (Windows)
//   ./serial_test /dev/ttyUSB0       (Linux)
//   serial_test COM3 9600            (optional baud rate, default 115200)

#include <cstdlib>
#include <iostream>
#include <string>

#include <asio.hpp>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "usage: serial_test <port> [baud]\n";
        return 1;
    }
    const std::string portName = argv[1];
    const unsigned int baud = (argc >= 3) ? static_cast<unsigned int>(std::atoi(argv[2])) : 115200;

    try {
        asio::io_context io;
        asio::serial_port port(io, portName);

        // 8N1: 8 data bits, no parity, 1 stop bit, no flow control
        port.set_option(asio::serial_port_base::baud_rate(baud));
        port.set_option(asio::serial_port_base::character_size(8));
        port.set_option(asio::serial_port_base::parity(asio::serial_port_base::parity::none));
        port.set_option(asio::serial_port_base::stop_bits(asio::serial_port_base::stop_bits::one));
        port.set_option(asio::serial_port_base::flow_control(asio::serial_port_base::flow_control::none));

        std::cout << "Listening on " << portName << " at " << baud << " baud. Ctrl+C to quit.\n";

        char buffer[256];
        std::string pending;  // bytes received but not yet ending in '\n'

        while (true) {
            // Blocks until at least one byte arrives; returns however many are ready
            const std::size_t n = port.read_some(asio::buffer(buffer));
            pending.append(buffer, n);

            // Print every complete line in the buffer
            std::size_t newline;
            while ((newline = pending.find('\n')) != std::string::npos) {
                std::string line = pending.substr(0, newline);
                pending.erase(0, newline + 1);

                if (!line.empty() && line.back() == '\r') {
                    line.pop_back();  // remove Windows-style line ending
                }
                if (!line.empty()) {
                    std::cout << line << '\n';
                }
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}