#pragma once
#include <string>

struct Task {
    int id;
    std::string title;
    std::string category;
    bool completed;
    std::string deadline;  // <- NEW

    Task(int id, const std::string& title, const std::string& category, bool completed = false, const std::string& deadline = "")
        : id(id), title(title), category(category), completed(completed), deadline(deadline) {
    }
};
