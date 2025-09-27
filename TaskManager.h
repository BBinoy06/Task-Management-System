#pragma once
#include <string>
#include <vector>
#include "Task.h"

class TaskManager {
private:
    int nextId;
    std::vector<Task> tasks;

public:
    TaskManager();

    void addTask(const std::string& title, const std::string& category, const std::string& deadline = "");
    void deleteTask(int id);
    void toggleTask(int id);
    void viewTasks() const;
    void saveTasks(const std::string& filename) const;
    void loadTasks(const std::string& filename);

    // New method to edit task details
    void editTask(int id, const std::string& newTitle, const std::string& newCategory, const std::string& newDeadline);
};
