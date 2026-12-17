#include "logger.hpp"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <ctime>
#include <iomanip>

void logEvent(const std::string& level,
              const std::string& message) {
    std::error_code error;
    std::filesystem::create_directories("logs", error);

    std::ofstream file("logs/sis.log", std::ios::app);

    if (!file) {
        std::cerr << "Unable to open log file.\n";
        std::clog << "[" << level << "] " << message << '\n';
        return;
    }

    auto now = std::time(nullptr);
    auto utc = std::gmtime(&now);

    if (utc != nullptr) {
        file << "[" << std::put_time(utc, "%Y-%m-%d %H:%M:%S")
             << " UTC] ";
    }

    file << "[" << level << "] " << message << '\n';
    file.flush();

    if (!file) {
        std::cerr << "Unable to write log file.\n";
        std::clog << "[" << level << "] " << message << '\n';
    }
}
