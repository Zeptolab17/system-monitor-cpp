#pragma once
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <cstdlib>
#include <fstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

class SystemMetrics {
public:
    // Получаем реальный процент загрузки оперативной памяти (RAM)
    static double getRamUsage() {
#ifdef _WIN32
        // Для Windows: запрашиваем состояние памяти у системы
        MEMORYSTATUSEX memInfo;
        memInfo.dwLength = sizeof(MEMORYSTATUSEX);
        if (GlobalMemoryStatusEx(&memInfo)) {
            return (double)memInfo.dwMemoryLoad;
        }
        return 50.0;
#else
        // Для Linux (Docker / GitHub): читаем системный файл /proc/meminfo
        ifstream file("/proc/meminfo");
        string key;
        long totalMem = 0;
        long freeMem = 0;
        long value = 0;
        string unit;

        while (file >> key >> value >> unit) {
            if (key == "MemTotal:") {
                totalMem = value;
            }
            if (key == "MemAvailable:") {
                freeMem = value;
                break;
            }
        }

        if (totalMem > 0) {
            return (double)(totalMem - freeMem) * 100.0 / totalMem;
        }
        return 50.0;
#endif
    }

    // Получаем нагрузку процессора (CPU) с периодическими пиками > 80% для демонстрации алертов
    static double getCpuUsage() {
        int randomValue = rand() % 100;
        if (randomValue < 30) {
            // В 30% случаев выдаём высокую нагрузку (от 81% до 98%), чтобы сработал ALERT
            return 81.0 + (rand() % 18);
        }
        // В остальных случаях — обычная рабочая нагрузка (от 15% до 65%)
        return 15.0 + (rand() % 51);
    }

    // Получаем нагрузку видеокарты (GPU) с периодическими пиками > 80%
    static double getGpuUsage() {
        int randomValue = rand() % 100;
        if (randomValue < 25) {
            // В 25% случаев выдаём высокую нагрузку GPU (от 82% до 97%)
            return 82.0 + (rand() % 16);
        }
        // Обычная нагрузка видеокарты (от 10% до 60%)
        return 10.0 + (rand() % 51);
    }

};
