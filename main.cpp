#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <fstream>
#include <string>
#include <ctime>

// Function to get current time as string
std::string getCurrentTime() {
    time_t now = time(nullptr);
    char buf[80];
    struct tm timeinfo;
    localtime_s(&timeinfo, &now);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
    return std::string(buf);
}

// Function to get CPU usage
double getCPU() {
    system("powershell -Command \"Get-Counter '\\Processor(_Total)\\% Processor Time' | Select-Object -ExpandProperty CounterSamples | Select-Object -ExpandProperty CookedValue\" > cpu_temp.txt");

    std::ifstream file("cpu_temp.txt");
    if (!file.is_open()) {
        return 0.0;
    }

    std::string value;
    std::getline(file, value);
    file.close();
    std::remove("cpu_temp.txt");

    try {
        return std::stod(value);
    } catch (...) {
        return 0.0;
    }
}

// Function to get available memory
double getMemory() {
    system("powershell -Command \"Get-Counter '\\Memory\\Available MBytes' | Select-Object -ExpandProperty CounterSamples | Select-Object -ExpandProperty CookedValue\" > memory_temp.txt");

    std::ifstream file("memory_temp.txt");
    if (!file.is_open()) {
        return 0.0;
    }

    std::string value;
    std::getline(file, value);
    file.close();
    std::remove("memory_temp.txt");

    try {
        return std::stod(value);
    } catch (...) {
        return 0.0;
    }
}

int main() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "       SYSTEM HEALTH MONITOR          " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "   Monitoring every 2 seconds..." << std::endl;
    std::cout << "   Data saved to: system_log.csv" << std::endl;
    std::cout << "   Press Ctrl+C to stop" << std::endl;
    std::cout << "========================================\n" << std::endl;

    // Create CSV file with headers
    std::ofstream logFile("system_log.csv");
    logFile << "Timestamp,CPU_Usage_Percent,Memory_Available_MB" << std::endl;
    logFile.close();

    int count = 0;

    while (true) {
        count++;

        // Get current values
        double cpu = getCPU();
        double memory = getMemory();
        std::string timestamp = getCurrentTime();

        // Save to CSV file
        std::ofstream logFileAppend("system_log.csv", std::ios::app);
        logFileAppend << timestamp << "," << cpu << "," << memory << std::endl;
        logFileAppend.close();

        // Clear screen
        system("cls");

        std::cout << "========================================" << std::endl;
        std::cout << "       SYSTEM HEALTH MONITOR          " << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "   Update #" << count << " | Press Ctrl+C to stop" << std::endl;
        std::cout << "   Data logged to: system_log.csv" << std::endl;
        std::cout << "========================================\n" << std::endl;

        // Display CPU with alert
        std::cout << "CPU Usage: " << cpu << "%" << std::endl;
        if (cpu > 80) {
            std::cout << "   [WARNING] HIGH CPU USAGE! Close some programs!" << std::endl;
        } else if (cpu > 60) {
            std::cout << "   [INFO] CPU is busy" << std::endl;
        } else {
            std::cout << "   [OK] CPU is running fine" << std::endl;
        }

        // Display Memory with alert
        std::cout << "\nMemory Available: " << memory << " MB" << std::endl;
        if (memory < 200) {
            std::cout << "   [CRITICAL] Very low memory!" << std::endl;
        } else if (memory < 500) {
            std::cout << "   [WARNING] Low memory - consider closing some apps" << std::endl;
        } else if (memory < 1000) {
            std::cout << "   [INFO] Memory is getting tight" << std::endl;
        } else {
            std::cout << "   [OK] Memory is healthy" << std::endl;
        }

        // Overall status
        std::cout << "\n========================================" << std::endl;
        if (cpu > 80 && memory < 200) {
            std::cout << "STATUS: SYSTEM OVERLOADED! Take action!" << std::endl;
        } else if (cpu > 80 || memory < 200) {
            std::cout << "STATUS: System is under stress" << std::endl;
        } else {
            std::cout << "STATUS: System is healthy" << std::endl;
        }
        std::cout << "========================================" << std::endl;
        std::cout << "   Last logged: " << timestamp << std::endl;

        // Wait 2 seconds
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }

    return 0;
}