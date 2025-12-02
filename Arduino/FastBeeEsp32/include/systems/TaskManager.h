#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

#include <Arduino.h>
#include <vector>

typedef void (*TaskFunction)(void*);

struct ScheduledTask {
    String name;
    TaskFunction function;
    void* parameter;
    unsigned long interval;
    unsigned long lastRun;
    bool enabled;
};

class TaskManager {
private:
    std::vector<ScheduledTask> tasks;
    
public:
    TaskManager();

    bool initialize();
    
    // 任务管理
    bool addTask(const String& name, TaskFunction func, void* param, 
                 unsigned long interval, bool enabled = true);
    bool removeTask(const String& name);
    bool enableTask(const String& name);
    bool disableTask(const String& name);
    
    // 任务执行
    void run();
    
    // 任务状态
    void listTasks();
    bool taskExists(const String& name);
    unsigned long getTaskCount() { return tasks.size(); }
};

#endif