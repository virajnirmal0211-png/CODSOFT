#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

// Enumeration for Task Priority
enum Priority { LOW, MEDIUM, HIGH };

// Helper function to convert Priority enum to String
string priorityToString(Priority p) {
    switch (p) {
        case LOW:    return "Low";
        case MEDIUM: return "Medium";
        case HIGH:   return "High";
        default:     return "Unknown";
    }
}

// Class representing a single Task
class Task {
private:
    int id;
    string title;
    string description;
    string dueDate;
    Priority priority;
    bool isCompleted;

public:
    Task(int id, string t, string d, string date, Priority p, bool status = false)
        : id(id), title(t), description(d), dueDate(date), priority(p), isCompleted(status) {}

    // Getters
    int getId() const { return id; }
    string getTitle() const { return title; }
    bool getStatus() const { return isCompleted; }

    // Setters
    void markComplete() { isCompleted = true; }
    
    // Display individual task details in a formatted row
    void displayTask() const {
        cout << left << setw(5) << id 
             << setw(20) << title 
             << setw(15) << dueDate 
             << setw(10) << priorityToString(priority)
             << setw(10) << (isCompleted ? "[DONE]" : "[PENDING]") 
             << endl;
    }

    // Data format for file saving
    string toFileData() const {
        return to_string(id) + "|" + title + "|" + description + "|" + dueDate + "|" + to_string(priority) + "|" + (isCompleted ? "1" : "0");
    }
};

// Manager class to handle the list of tasks
class ToDoList {
private:
    vector<Task> tasks;
    string filename = "todo_data.txt";

public:
    ToDoList() {
        loadFromFile();
    }

    void addTask() {
        int id = tasks.empty() ? 1 : tasks.back().getId() + 1;
        string title, desc, date;
        int prioInput;

        cin.ignore(); // Clear buffer
        cout << "\nEnter Task Title: ";
        getline(cin, title);
        cout << "Enter Description: ";
        getline(cin, desc);
        cout << "Enter Due Date (DD/MM/YYYY): ";
        getline(cin, date);
        cout << "Select Priority (0: Low, 1: Medium, 2: High): ";
        cin >> prioInput;

        Priority p = static_cast<Priority>(prioInput);
        tasks.push_back(Task(id, title, desc, date, p));
        
        cout << "\n>>> Task added successfully!\n";
        saveToFile();
    }

    void showTasks() {
        if (tasks.empty()) {
            cout << "\nYour list is currently empty.\n";
            return;
        }

        cout << "\n----------------------------------------------------------------------\n";
        cout << left << setw(5) << "ID" << setw(20) << "Title" << setw(15) << "Due Date" << setw(10) << "Prio" << setw(10) << "Status" << endl;
        cout << "----------------------------------------------------------------------\n";
        
        for (const auto& task : tasks) {
            task.displayTask();
        }
        cout << "----------------------------------------------------------------------\n";
    }

    void completeTask() {
        int id;
        cout << "\nEnter Task ID to mark as complete: ";
        cin >> id;

        for (auto& task : tasks) {
            if (task.getId() == id) {
                task.markComplete();
                cout << "\n>>> Task #" << id << " updated!\n";
                saveToFile();
                return;
            }
        }
        cout << "\nTask ID not found.\n";
    }

    void deleteTask() {
        int id;
        cout << "\nEnter Task ID to delete: ";
        cin >> id;

        auto it = remove_if(tasks.begin(), tasks.end(), [id](const Task& t) {
            return t.getId() == id;
        });

        if (it != tasks.end()) {
            tasks.erase(it, tasks.end());
            cout << "\n>>> Task deleted successfully.\n";
            saveToFile();
        } else {
            cout << "\nTask ID not found.\n";
        }
    }

    void saveToFile() {
        ofstream outFile(filename);
        for (const auto& task : tasks) {
            outFile << task.toFileData() << endl;
        }
        outFile.close();
    }

    void loadFromFile() {
        ifstream inFile(filename);
        if (!inFile) return;

        tasks.clear();
        string line;
        while (getline(inFile, line)) {
            // This is a basic parser for the "|" delimited format
            size_t pos = 0;
            vector<string> tokens;
            while ((pos = line.find("|")) != string::npos) {
                tokens.push_back(line.substr(0, pos));
                line.erase(0, pos + 1);
            }
            tokens.push_back(line);

            if (tokens.size() == 6) {
                tasks.push_back(Task(stoi(tokens[0]), tokens[1], tokens[2], tokens[3], 
                               static_cast<Priority>(stoi(tokens[4])), tokens[5] == "1"));
            }
        }
        inFile.close();
    }
};

// Main Driver Program
int main() {
    ToDoList myTasks;
    int choice;

    while (true) {
        cout << "\n===== ADVANCED TO-DO SYSTEM =====";
        cout << "\n1. View All Tasks";
        cout << "\n2. Add New Task";
        cout << "\n3. Mark Task as Complete";
        cout << "\n4. Delete Task";
        cout << "\n5. Exit";
        cout << "\nChoose an option: ";
        
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case 1: myTasks.showTasks(); break;
            case 2: myTasks.addTask(); break;
            case 3: myTasks.completeTask(); break;
            case 4: myTasks.deleteTask(); break;
            case 5: 
                cout << "Saving and exiting... Goodbye!\n";
                return 0;
            default: cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}