#include <fstream>
#include <iostream>
#include <string>

// A deliberately small demonstration, unrelated to the assessed telemetry solution.
const char* platform() {
#if defined(_WIN32)
    return "Windows";
#elif defined(__linux__)
    return "Linux";
#elif defined(__APPLE__)
    return "macOS";
#else
    return "Other";
#endif
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: portable_demo <text-file>\n";
        return 2;
    }
    std::ifstream input(argv[1]);
    if (!input) {
        std::cerr << "Cannot open input file\n";
        return 1;
    }
    std::string message;
    if (!std::getline(input, message)) {
        std::cerr << "No input line\n";
        return 1;
    }
    // Accept CRLF as well as LF when reading a file created on another OS.
    if (!message.empty() && message.back() == '\r') {
        message.pop_back();
    }
    std::cout << "Platform: " << platform() << '\n';
    std::cout << "Message: " << message << '\n';
    return 0;
}
