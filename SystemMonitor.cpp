#include "SystemMonitor.h"
#include "SystemMetrics.h"
#include <thread>
#include <chrono>
#include <atomic>
#include <ctime>

using namespace std;

// Поток 1: собирает данные CPU, RAM и GPU каждую секунду
void collectorWorker(SystemMonitor& monitor, atomic<bool>& isRunning) {
    while (isRunning) {
        double cpu = SystemMetrics::getCpuUsage();
        double ram = SystemMetrics::getRamUsage();
        double gpu = SystemMetrics::getGpuUsage();

        monitor.recordMetrics(cpu, ram, gpu);

        if (monitor.checkAlert(cpu, ram, gpu)) {
            cout << "[ТРЕВОГА] Превышен порог 80%! CPU: " << cpu
                << "% | RAM: " << ram << "% | GPU: " << gpu << "%\n";
        }
        else {
            cout << "[ОК]      Замер записан. CPU: " << cpu
                << "% | RAM: " << ram << "% | GPU: " << gpu << "%\n";
        }

        this_thread::sleep_for(chrono::seconds(1));
    }
}

// Поток 2: параллельно выводит текущую статистику каждые 2 секунды
void reporterWorker(SystemMonitor& monitor, atomic<bool>& isRunning) {
    while (isRunning) {
        this_thread::sleep_for(chrono::seconds(2));
        cout << "--- [ОТЧЁТ ПОТОКА] Всего записей: " << monitor.getRecordsCount()
            << " | Тревог (>80%): " << monitor.getAlertsCount() << " ---\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(1251); // Родная русская кодировка Visual Studio!
#endif

    srand((unsigned int)time(0));

    SystemMonitor monitor("monitor.log", 80.0);
    atomic<bool> isRunning(true);

    cout << "Запуск мониторинга системы (сессия 6 секунд)...\n\n";

    // Запускаем 2 параллельных потока
    thread t1(collectorWorker, ref(monitor), ref(isRunning));
    thread t2(reporterWorker, ref(monitor), ref(isRunning));

    // Ждём 6 секунд работы
    this_thread::sleep_for(chrono::seconds(6));

    // Останавливаем потоки и ждём их завершения
    isRunning = false;
    t1.join();
    t2.join();

    // Итоговая аналитика за всю сессию
    cout << "\n========================================\n";
    cout << "Мониторинг завершён! Итоговая сводка:\n";
    cout << "Всего замеров       : " << monitor.getRecordsCount() << "\n";
    cout << "Всего тревог (>80%) : " << monitor.getAlertsCount() << "\n";
    cout << "Пик нагрузки CPU    : " << monitor.getMaxCpu() << "%\n";
    cout << "Пик нагрузки GPU    : " << monitor.getMaxGpu() << "%\n";
    cout << "Средняя загрузка RAM: " << monitor.getAverageRam() << "%\n";
    cout << "Логи сохранены в    : monitor.log\n";
    cout << "========================================\n";

    return 0;
}
