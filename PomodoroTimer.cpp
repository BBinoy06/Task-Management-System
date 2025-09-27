#include <windows.h>          // Required headers for Windows GUI
#include <string>             // Supports use of wide strings (std::wstring)
#include <thread>             // For running the timer in parallel
#include <chrono>             // For controlling time intervals (1-second delay)
#include <sstream>            // For converting numbers to formatted strings
#include "PomodoroTimer.h"    // Header file declaring functions for the Pomodoro

// Define IDs to identify GUI controls (timer, button, points)
#define ID_TIMER_LABEL 1
#define ID_START_BUTTON 2
#define ID_POINTS_LABEL 3

HWND hTimerLabel, hPointsLabel;  // Handles to timer label and points label
int duration = 60;               // 1500 for real Pomodoro: 25 mins
bool running = false;            // Is the timer currently running?
int guiPoints = 0;               // Points earned 
bool sessionCompleted = false;  // Check if session was completed

// Function to format seconds into MM:SS string format
std::wstring formatTime(int seconds) {
    int minutes = seconds / 60;
    int secs = seconds % 60;
    std::wstringstream ss;
    ss << (minutes < 10 ? L"0" : L"") << minutes << L":"   // Pad minutes and seconds with 0 if needed
        << (secs < 10 ? L"0" : L"") << secs;
    return ss.str(); // Return formatted time as wide string
}

// Function to update timer countdown and handle session completion
void updateTimer(HWND hWnd) {
    // Loop until the timer ends or the user stops it
    while (running && duration >= 0) {
        std::wstring timeStr = formatTime(duration);              // Get formatted time
        SetWindowText(hTimerLabel, timeStr.c_str());              // Update timer label
        std::this_thread::sleep_for(std::chrono::seconds(1));     // Wait 1s
        duration--;                                               // Decrease time
    }

    // If the countdown is over and timer was running
    if (duration < 0 && running) {
        MessageBox(hWnd, L"Pomodoro session complete!", L"Done", MB_OK | MB_ICONINFORMATION);

        guiPoints++;                 // Increase the points
        sessionCompleted = true;    // Mark the session as completed

        // Update the points label with new value
        std::wstring pointsStr = L"Points: " + std::to_wstring(guiPoints);
        SetWindowText(hPointsLabel, pointsStr.c_str());

        // Reset timer for next session
        duration = 60;  // Use 1500 for real Pomodoro
        running = false;
    }
}

// This function handles messages and events for the window (e.g., button clicks)
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE: {
        // Create and display the timer label
        hTimerLabel = CreateWindow(L"STATIC", formatTime(duration).c_str(),
            WS_VISIBLE | WS_CHILD | SS_CENTER,     // Style flags
            50, 30, 150, 40,                        // Position and size
            hwnd, (HMENU)ID_TIMER_LABEL, NULL, NULL);

        // Create and display the points label
        hPointsLabel = CreateWindow(L"STATIC", L"Points: 0",
            WS_VISIBLE | WS_CHILD | SS_CENTER,
            50, 120, 150, 40,
            hwnd, (HMENU)ID_POINTS_LABEL, NULL, NULL);

        // Create the Start button
        CreateWindow(L"BUTTON", L"Start",
            WS_VISIBLE | WS_CHILD,
            80, 80, 90, 30,
            hwnd, (HMENU)ID_START_BUTTON, NULL, NULL);
        break;
    }

                  // When the user clicks a button
    case WM_COMMAND:
        if (LOWORD(wParam) == ID_START_BUTTON && !running) {
            running = true;                          // Start button clicked and timer not running
            sessionCompleted = false;                // Reset the session flag
            std::thread(updateTimer, hwnd).detach(); // Run timer in background
        }
        break;

        // When the window is closing
    case WM_DESTROY:
        running = false;       // Stop timer
        PostQuitMessage(0);    // Exit program
        break;

        // Default handling for other messages
    default:
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

// Function creates and displays the main Pomodoro GUI window
void launchPomodoroGUI() {
    HINSTANCE hInstance = GetModuleHandle(NULL);         // Get instance (id) of current app
    const wchar_t CLASS_NAME[] = L"PomodoroTimerWindow"; // Window class name

    WNDCLASS wc = {}; // Structure to store all settings for the window
    wc.lpfnWndProc = WindowProc;                     // Click/event handler
    wc.hInstance = hInstance;                        // App instance
    wc.lpszClassName = CLASS_NAME;                   // Class name
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);   // White background

    RegisterClass(&wc);  // Register the window class

    // Create the actual window
    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, L"Pomodoro Timer",                 // Class and window title
        WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME ^ WS_MAXIMIZEBOX, // Basic window style, remove resize/maximize
        CW_USEDEFAULT, CW_USEDEFAULT, 280, 180,           // Position (let Windows pick) and size: 280*180 pixels
        NULL, NULL, hInstance, NULL                       // No parent window, menu, or extra settings
    );

    if (hwnd == NULL) return; // If creation failed then exit

    // Show the window and make sure it’s updated
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    // Message loop ~ keeps the window running until it's closed
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);   // Translate character inputs
        DispatchMessage(&msg);    // Send to WindowProc
    }
}

// Function to mark a Pomodoro session as completed
void completePomodoro() {
    // No action needed here—status already tracked internally
}

// Returns whether the last Pomodoro session was completed
bool wasPomodoroCompleted() {
    return sessionCompleted;
}
