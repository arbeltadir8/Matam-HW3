

#include "TaskManager.h"
#include "Task.h"
#include <stdexcept>


TaskManager::TaskManager() : persons(0), task_counter(0) {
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

    //give task an id
    Task tempTask(task);
    tempTask.setId(task_counter++);

    for (int i = 0; i < persons; i++) {
        if (workers[i].getName() == personName) {
            workers[i].assignTask(tempTask);
            return;
        }
    }

    if (persons < 10) {
        Person newWorker(personName);
        addWorker(newWorker);
        workers[persons - 1].assignTask(tempTask);
    }
    else {
        throw std::runtime_error("TaskManager::assignTask");
    }
}

void TaskManager::completeTask(const string& personName) {
    for (int i = 0; i < persons; i++) {
        if (workers[i].getName() == personName) {
            try {
                workers[i].completeTask();
                return;
            }
            catch (std::runtime_error&) {
                throw;
            }
        }
    }
}

void TaskManager::bumpPriorityByType(TaskType type, int priority) {
    if (priority <= 0)
        return;
    for (Person& worker : workers)
    {
        worker.setTasks(worker.getTasks()
                              .apply(
                                  [type, priority](const Task& task) {
                                      if (task.getType() == type) {
                                          Task temp_task(task.getPriority() + priority,
                                                         task.getType(), task.getDescription());
                                          temp_task.setId(task.getId());
                                          return temp_task;
                                      }
                                      else return task;
                                  }
                              ));
    }

    /*
    if (priority <= 0) {
        return;
    }

    string taskType = taskTypeToString(type);
    for (int i = 0; i < 10; i++) {
        const SortedList<Task> workerTasks = workers[i].getTasks();
        SortedList<Task> newTasks;


        for (const Task& task : workerTasks) {
            if (task.getType() == type) {
                Task newTask(task.getPriority() + priority, task.getType(),
                             task.getDescription());
                newTask.setId(task.getId());
                newTasks.insert(newTask);
            }
            else {
                newTasks.insert(task);
            }
        }
        workers[i].setTasks(newTasks);
    }
    */
}

void TaskManager::printAllEmployees() const {
    for (int i = 0; i < persons; i++) {
        std::cout << workers[i];
        std::cout << std::endl;
    }
}

void TaskManager::printAllTasks() const {
    SortedList<Task> temp;
    for (int i = 0; i < persons; i++) {
        for (Task task : workers[i].getTasks()) {
            temp.insert(task);
        }
    }
    for (Task task : temp) {
        std::cout << task << std::endl;
    }
}


void TaskManager::printTasksByType(TaskType type) const {
    SortedList<Task> temp;
    for (int i = 0; i < persons; i++) {
        for (Task task : workers[i].getTasks().filter([type](const Task& task) {
            return task.getType() == type;
        })) {
            temp.insert(task);
        }
    }
    for (Task task : temp) {
        std::cout << task << std::endl;
    }
}

