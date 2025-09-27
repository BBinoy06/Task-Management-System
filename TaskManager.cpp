#include "TaskManager.h"
#include <iostream>   // For std::cout, std::cin, etc.
#include <fstream>    // For file handling (reading/writing tasks)
#include <algorithm>  // For std::remove_if - used to delete tasks

// Starts counting task IDs from 1
TaskManager::TaskManager() : nextId(1) {}

// Adds a new task with a title, category, and deadline
void TaskManager::addTask(const std::string& title, const std::string& category, const std::string& deadline) {
    // Add a Task object to the vector 'tasks' with the next available ID
    // The task starts as not completed (false)
    tasks.emplace_back(nextId++, title, category, false, deadline);
}

// Deletes a task by ID
void TaskManager::deleteTask(int id) {
    // Use remove_if to filter out the task with the given ID from the tasks vector
    tasks.erase(std::remove_if(tasks.begin(), tasks.end(),
        [id](const Task& t) { return t.id == id; }), // Lambda checks if ID matches
        tasks.end()); // erase removes the filtered task
}

// Toggles the completion status of a task (complete / uncomplete)
void TaskManager::toggleTask(int id) {
    for (auto& task : tasks) {  // Loop through all tasks
        if (task.id == id) {    // If the task ID matches
            task.completed = !task.completed;  // Flip true to false or false to true
            break;  // Exit the loop once the task is found
        }
    }
}

// Displays all tasks on the console
void TaskManager::viewTasks() const {
    if (tasks.empty()) {  // If no tasks exist
        std::cout << "No tasks available.\n";
        return;
    }

    // Loop through all tasks and display their details
    for (const auto& task : tasks) {
        std::cout << "[" << (task.completed ? "X" : " ") << "] "  // Show X if completed
            << task.id << ": " << task.title << " (" << task.category << ")";
        if (!task.deadline.empty()) {  // If deadline is not empty, show it
            std::cout << " | Deadline: " << task.deadline;
        }
        std::cout << "\n";  // New line after each task
    }
}

// Saves all tasks to a file so they persist between sessions
void TaskManager::saveTasks(const std::string& filename) const {
    std::ofstream out(filename);  // Open a file for writing
    for (const auto& task : tasks) {
        // Write each task as a line with fields separated by '|'
        out << task.id << "|" << task.title << "|" << task.category << "|" << task.completed << "|" << task.deadline << "\n";
    }
}

// Loads tasks from a file and fills the task list
void TaskManager::loadTasks(const std::string& filename) {
    std::ifstream in(filename);  // Open the file for reading
    tasks.clear();  // Clear the current task vector before filling new data

    std::string line;
    while (std::getline(in, line)) { // Read file line-by-line
        int id;
        std::string title, category, deadline;
        bool completed;

        // Find positions of each '|' separator
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);
        size_t pos4 = line.find('|', pos3 + 1);

        // Skip line if any separator is missing (malformed)
        if (pos1 == std::string::npos || pos2 == std::string::npos ||
            pos3 == std::string::npos || pos4 == std::string::npos)
            continue;

        // Extract and convert each field from the line
        id = std::stoi(line.substr(0, pos1));  // Convert string to int
        title = line.substr(pos1 + 1, pos2 - pos1 - 1);
        category = line.substr(pos2 + 1, pos3 - pos2 - 1);
        completed = std::stoi(line.substr(pos3 + 1, pos4 - pos3 - 1));
        deadline = line.substr(pos4 + 1);

        // Add the loaded task to the vector
        tasks.emplace_back(id, title, category, completed, deadline);

        // Ensure nextId is set to a value higher than any loaded ID
        nextId = std::max(nextId, id + 1);
    }
}

// Allows the user to change the details of an existing task
void TaskManager::editTask(int id, const std::string& newTitle, const std::string& newCategory, const std::string& newDeadline) {
    for (auto& task : tasks) {  // Loop through all tasks
        if (task.id == id) {    // Find task with matching ID
            // Only update if a new (non-empty) value was provided
            if (!newTitle.empty()) task.title = newTitle;
            if (!newCategory.empty()) task.category = newCategory;
            if (!newDeadline.empty()) task.deadline = newDeadline;

            std::cout << "Task updated successfully!\n";
            return;
        }
    }
    // If task was not found, show a message
    std::cout << "Task with ID " << id << " not found.\n";
}
