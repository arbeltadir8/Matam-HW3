

#include "TaskManager.h"
#include <stdexcept>


TaskManager::TaskManager() {
}

bool TaskManager::addWorker(const Person& newWorker) {
    if (persons >= 10) {
        return false;
    }
    this->workers[persons] = newWorker;
    persons++;
    return true;
}

void TaskManager::assignTask(const string& personName, const Task& task) {
    for (int i = 0; i < 10; i++) {
        if (workers[i].getName() == personName) {
            workers[i].assignTask(task);
            return;
        }
    }

    if (persons < 10) {
        Person newWorker(personName);
        addWorker(newWorker);
        workers[persons].assignTask(task);
    }
    else {
        throw std::runtime_error("TaskManager::assignTask");
    }
}

void TaskManager::completeTask(const string& personName) {
    for (int i = 0; i < 10; i++) {
        if (workers[i].getName() == personName) {
            try {
                workers[i].completeTask();
            }
            catch (std::runtime_error&) {
                return;
            }
        }
    }
}

void TaskManager::bumpPriorityByType(TaskType type, int priority) {
    if(priority <= 0) {
        return ;
    }

    string taskType = taskTypeToString(type);
    for(int i = 0 ; i < 10 ; i++) {
        
    }
}
