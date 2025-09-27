#include "TaskManager.h" 
#include "PomodoroTimer.h" // Classes for the Pomodoro Timer + managing things related to tasks
#include <iostream>
#include <fstream>          // Header files for file handling
#include <unordered_map>    // To store key-value pairs (like a dictionary in Python) - used for storing usernames and passwords
#include <algorithm>        // Provides functions to sort, edit data, etc. - used for trimming strings
#include <cctype>           // To work with character handling - like checking if a character is a digit or whitespace

using namespace std;

// Function to remove extra spaces from the beginning and end of a string - avoids login issues due to whitespace
string trim(const string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");  // Find first non-whitespace character
    size_t end = str.find_last_not_of(" \t\n\r");     // Find last non-whitespace character
    return (start == string::npos) ? "" : str.substr(start, end - start + 1);  // Return trimmed string or empty if only spaces
}

// Function to load users' data from a file and store it in an unordered map (like a dictionary)
unordered_map<string, string> loadUsers(const string& filename) {
    unordered_map<string, string> users;  // Map to store username-password pairs
    ifstream in(filename);                // Open file for reading
    string line;
    while (getline(in, line)) {
        size_t delim = line.find(':');    // Look for ':' separator
        if (delim != string::npos) {
            string username = trim(line.substr(0, delim));        // Trim and extract username
            string password = trim(line.substr(delim + 1));       // Trim and extract password
            users[username] = password;                           // Store in map
        }
    }
    return users;  // Return loaded users
}

// Function to register a new user
void registerUser(const string& filename) {
    string username, password;
    cout << "Register\nUsername: ";  // Ask for username
    cin >> username;
    cout << "Password: ";            // Ask for password
    cin >> password;

    ofstream out(filename, ios::app);                  // Open file in append mode
    out << username << ":" << password << "\n";        // Write new user credentials to file
    cout << "Registration successful!\n";
}

// Function to authenticate users by checking credentials from file
bool loginUser(const string& filename, string& loggedInUser) {
    string username, password;
    cout << "Login\nUsername: ";  // Ask for username
    cin >> username;
    cout << "Password: ";         // Ask for password
    cin >> password;

    username = trim(username);    // Clean up input
    password = trim(password);

    auto users = loadUsers(filename);  // Load users from file

    // Check if username exists and password matches
    if (users.count(username) && users[username] == password) {
        cout << "Login successful!\n";
        loggedInUser = username;  // Store logged-in username
        return true;              // Successful login
    }

    cout << "Invalid username or password.\n";  // Invalid credentials
    return false;
}

int main() {
    const string userFile = "users.txt";  // File that stores user login data
    string currentUser;                   // Track the logged-in user
    int points = 0;                       // Track Pomodoro points

    // Authentication loop
    while (true) {
        cout << "\n1. Register\n2. Login\nEnter choice: ";
        int authChoice;
        cin >> authChoice;

        if (authChoice == 1) {
            registerUser(userFile);  // Call register function
        }
        else if (authChoice == 2) {
            if (loginUser(userFile, currentUser)) {
                break;  // Exit loop if login is successful
            }
        }
        else {
            cout << "Invalid option.\n";  // Handle invalid choices
        }
    }

    TaskManager manager;                    // Create TaskManager object
    manager.loadTasks("tasks.txt");         // Load existing tasks

    int choice;
    do {
        // Main menu for task management
        cout << "\n--- Task Manager ---\n";
        cout << "1. Add Task\n";
        cout << "2. Delete Task\n";
        cout << "3. Complete/Uncomplete Task\n";
        cout << "4. View Tasks\n";
        cout << "5. Save Tasks\n";
        cout << "6. Start Pomodoro Timer (GUI)\n";
        cout << "7. Edit Task\n";
        cout << "0. Exit\n";
        cout << "Current Points: " << points << "\n";  // Show current Pomodoro points
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();  // Clear input buffer

        switch (choice) {
        case 1: {  // Add Task
            string title, category, deadline;
            cout << "Enter title: ";
            getline(cin, title);
            cout << "Enter category: ";
            getline(cin, category);
            cout << "Enter deadline (or leave empty): ";
            getline(cin, deadline);
            manager.addTask(title, category, deadline);  // Add to task list
            break;
        }
        case 2: {  // Delete Task
            int id;
            cout << "Enter task ID to delete: ";
            cin >> id;
            manager.deleteTask(id);  // Delete task by ID
            break;
        }
        case 3: {  // Toggle Completion
            int id;
            cout << "Enter task ID to toggle completion: ";
            cin >> id;
            manager.toggleTask(id);  // Toggle completed/uncompleted
            break;
        }
        case 4:
            manager.viewTasks();  // Display tasks
            break;
        case 5:
            manager.saveTasks("tasks.txt");  // Save tasks to file
            break;
        case 6:
            launchPomodoroGUI();   // Launch Pomodoro Timer window
            completePomodoro();    // Track Pomodoro completion
            points++;              // Increment Pomodoro points
            break;
        case 7: {  // Edit Task
            int id;
            string newTitle, newCategory, newDeadline;

            cout << "Enter task ID to edit: ";
            cin >> id;
            cin.ignore();

            cout << "Enter new title (or leave empty to keep current): ";
            getline(cin, newTitle);
            cout << "Enter new category (or leave empty to keep current): ";
            getline(cin, newCategory);
            cout << "Enter new deadline (or leave empty to keep current): ";
            getline(cin, newDeadline);

            manager.editTask(id, newTitle, newCategory, newDeadline);  // Update task
            break;
        }
        case 0:
            manager.saveTasks("tasks.txt");  // Save tasks before exiting
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice.\n";  // Handle invalid menu options
        }
    } while (choice != 0);  // Loop until user chooses to exit

    return 0;  // Exit program
}