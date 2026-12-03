#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <mutex>

using namespace std;

// Структура одной записи замера (CPU, RAM и GPU)
struct MetricRecord {
    double cpuPercent;
    double ramPercent;
    double gpuPercent;
    bool isAlert;
};

class SystemMonitor {
private:
    string logFileName;            // Имя файла логов
    double alertThreshold;         // Порог тревоги (80.0%)
    vector<MetricRecord> history;  // Вся история замеров
    mutex dataMutex;               // Защита данных при работе нескольких потоков

public:
    // Конструктор
    SystemMonitor(string fileName = "monitor.log", double threshold = 80.0) {
        logFileName = fileName;
        alertThreshold = threshold;
    }

    // Проверка: превышен ли порог 80% хотя бы по одному компоненту (CPU, RAM или GPU)
    bool checkAlert(double cpu, double ram, double gpu) const {
        if (cpu > alertThreshold || ram > alertThreshold || gpu > alertThreshold) {
            return true;
        }
        return false;
    }

    // Сохранение нового замера в историю и в файл
    void recordMetrics(double cpu, double ram, double gpu) {
        lock_guard<mutex> lock(dataMutex);

        bool alert = checkAlert(cpu, ram, gpu);
        MetricRecord record;
        record.cpuPercent = cpu;
        record.ramPercent = ram;
        record.gpuPercent = gpu;
        record.isAlert = alert;

        history.push_back(record);

        // Открываем файл на дозапись в конец (ios::app)
        ofstream logFile(logFileName, ios::app);
        if (logFile.is_open()) {
            logFile << "CPU: " << cpu << "% | RAM: " << ram << "% | GPU: " << gpu << "%";
            if (alert) {
                logFile << " [ТРЕВОГА! > " << alertThreshold << "%]";
            }
            logFile << "\n";
        }
    }

    // Количество всех записей
    int getRecordsCount() {
        lock_guard<mutex> lock(dataMutex);
        return (int)history.size();
    }

    // Подсчёт количества тревог (> 80%)
    int getAlertsCount() {
        lock_guard<mutex> lock(dataMutex);
        int count = 0;
        for (const MetricRecord& rec : history) {
            if (rec.isAlert) {
                count++;
            }
        }
        return count;
    }

    // Поиск максимальной нагрузки CPU
    double getMaxCpu() {
        lock_guard<mutex> lock(dataMutex);
        double maxCpu = 0.0;
        for (const MetricRecord& rec : history) {
            if (rec.cpuPercent > maxCpu) {
                maxCpu = rec.cpuPercent;
            }
        }
        return maxCpu;
    }

    // Поиск максимальной нагрузки GPU
    double getMaxGpu() {
        lock_guard<mutex> lock(dataMutex);
        double maxGpu = 0.0;
        for (const MetricRecord& rec : history) {
            if (rec.gpuPercent > maxGpu) {
                maxGpu = rec.gpuPercent;
            }
        }
        return maxGpu;
    }

    // Подсчёт средней нагрузки RAM
    double getAverageRam() {
        lock_guard<mutex> lock(dataMutex);
        if (history.empty()) {
            return 0.0;
        }
        double sum = 0.0;
        for (const MetricRecord& rec : history) {
            sum = sum + rec.ramPercent;
        }
        return sum / history.size();
    }
};
