/**
 *@description: 
 *@author: kerwincui
 *@copyright:FastBee All rights reserved.
 *@date: 2025-12-02 17:32:59
 */

#include "systems/TaskManager.h"
#include <core/SystemConstants.h>

TaskManager::TaskManager() {
    tasks.reserve(TaskScheduler::MAX_TASKS);
}

bool TaskManager::initialize() {
    Serial.println("Task Manager: Initializing...");
    
    // 清空任务列表（如果需要）
    // tasks.clear();
    
    // 这里可以添加初始化逻辑，比如：
    // - 从配置加载任务
    // - 初始化系统默认任务
    // - 设置任务管理器状态
    
    Serial.println("Task Manager: Initialization completed");
    Serial.printf("Task Manager: Capacity for %d tasks\n", TaskScheduler::MAX_TASKS);
    
    return true;
}

bool TaskManager::addTask(const String& name, TaskFunction func, void* param, 
                         unsigned long interval, bool enabled) {
    if (tasks.size() >= TaskScheduler::MAX_TASKS) {
        return false;
    }
    
    // 检查任务是否已存在
    for (auto& task : tasks) {
        if (task.name == name) {
            return false;
        }
    }
    
    ScheduledTask newTask;
    newTask.name = name;
    newTask.function = func;
    newTask.parameter = param;
    newTask.interval = interval;
    newTask.lastRun = 0;
    newTask.enabled = enabled;
    
    tasks.push_back(newTask);
    return true;
}

bool TaskManager::removeTask(const String& name) {
    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
        if (it->name == name) {
            tasks.erase(it);
            return true;
        }
    }
    return false;
}

bool TaskManager::enableTask(const String& name) {
    for (auto& task : tasks) {
        if (task.name == name) {
            task.enabled = true;
            return true;
        }
    }
    return false;
}

bool TaskManager::disableTask(const String& name) {
    for (auto& task : tasks) {
        if (task.name == name) {
            task.enabled = false;
            return true;
        }
    }
    return false;
}

void TaskManager::run() {
    unsigned long currentTime = millis();
    
    for (auto& task : tasks) {
        if (!task.enabled) {
            continue;
        }
        
        // 检查是否到了执行时间
        if (currentTime - task.lastRun >= task.interval) {
            task.function(task.parameter);
            task.lastRun = currentTime;
        }
    }
}

void TaskManager::listTasks() {
    Serial.println("=== Scheduled Tasks ===");
    for (auto& task : tasks) {
        Serial.printf("Task: %s, Interval: %lu ms, Enabled: %s\n",
                     task.name.c_str(), task.interval, 
                     task.enabled ? "Yes" : "No");
    }
}

bool TaskManager::taskExists(const String& name) {
    for (auto& task : tasks) {
        if (task.name == name) {
            return true;
        }
    }
    return false;
}