#include <gtest/gtest.h>
#include "SystemMonitor.h"

using namespace std;

// Тест 1: Проверка срабатывания порога тревоги (> 80%) по CPU, RAM и GPU
TEST(MonitorTest, CheckAlertThreshold) {
    SystemMonitor monitor("test.log", 80.0);

    EXPECT_FALSE(monitor.checkAlert(50.0, 60.0, 40.0)); // Все в норме -> false
    EXPECT_TRUE(monitor.checkAlert(85.0, 60.0, 40.0));  // CPU > 80% -> true
    EXPECT_TRUE(monitor.checkAlert(40.0, 90.0, 40.0));  // RAM > 80% -> true
    EXPECT_TRUE(monitor.checkAlert(40.0, 50.0, 88.0));  // GPU > 80% -> true
}

// Тест 2: Проверка подсчёта записей и количества тревог
TEST(MonitorTest, CheckCounts) {
    SystemMonitor monitor("test.log", 80.0);
    monitor.recordMetrics(40.0, 50.0, 30.0); // норма
    monitor.recordMetrics(90.0, 60.0, 40.0); // тревога по CPU
    monitor.recordMetrics(30.0, 55.0, 85.0); // тревога по GPU

    EXPECT_EQ(monitor.getRecordsCount(), 3);
    EXPECT_EQ(monitor.getAlertsCount(), 2);
}

// Тест 3: Проверка аналитики (пиковый CPU, пиковый GPU и средняя RAM)
TEST(MonitorTest, CheckAnalytics) {
    SystemMonitor monitor("test.log", 80.0);
    monitor.recordMetrics(20.0, 40.0, 35.0);
    monitor.recordMetrics(75.0, 60.0, 88.0);

    EXPECT_DOUBLE_EQ(monitor.getMaxCpu(), 75.0);
    EXPECT_DOUBLE_EQ(monitor.getMaxGpu(), 88.0);
    EXPECT_DOUBLE_EQ(monitor.getAverageRam(), 50.0);
}
