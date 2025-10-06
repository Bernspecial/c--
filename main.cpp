#include <iostream>
#include <vector>
#include <fstream>
#include <string>

// Task class
class Task {
public:
    std::string name;
    bool completed;

    Task(std::string n) : name(n), completed(false) {}

    void markComplete() {
        completed = true;
    }
};

// Function declarations
void addTask(std::vector<Task>& tasks);
void removeTask(std::vector<Task>& tasks);
void viewTasks(const std::vector<Task>& tasks);
void saveTasks(const std::vector<Task>& tasks, const std::string& filename);
void loadTasks(std::vector<Task>& tasks, const std::string& filename);

int main() {
    std::vector<Task> tasks;
    std::string filename = "tasks.txt";

    loadTasks(tasks, filename);

    int choice;
    do {
        std::cout << "\n=== To-Do List Manager ===\n";
        std::cout << "1. Add Task\n";
        std::cout << "2. Remove Task\n";
        std::cout << "3. View Tasks\n";
        std::cout << "4. Exit\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        std::cin.ignore(); // ignore leftover newline

        switch(choice) {
            case 1: addTask(tasks); break;
            case 2: removeTask(tasks); break;
            case 3: viewTasks(tasks); break;
            case 4: saveTasks(tasks, filename); std::cout << "Tasks saved. Exiting...\n"; break;
            default: std::cout << "Invalid choice. Try again.\n"; 
        }
    } while(choice != 4);

    return 0;
}

// Function definitions
void addTask(std::vector<Task>& tasks) {
    std::string name;
    std::cout << "Enter task name: ";
    std::getline(std::cin, name);
    tasks.push_back(Task(name));
    std::cout << "Task added!\n";
}

void removeTask(std::vector<Task>& tasks) {
    if(tasks.empty()) {
        std::cout << "No tasks to remove.\n";
        return;
    }
    int index;
    viewTasks(tasks);
    std::cout << "Enter task number to remove: ";
    std::cin >> index;
    std::cin.ignore();
    if(index > 0 && index <= tasks.size()) {
        tasks.erase(tasks.begin() + (index - 1));
        std::cout << "Task removed!\n";
    } else {
        std::cout << "Invalid task number.\n";
    }
}

void viewTasks(const std::vector<Task>& tasks) {
    if(tasks.empty()) {
        std::cout << "No tasks available.\n";
        return;
    }
    std::cout << "\nTasks:\n";
    for(size_t i = 0; i < tasks.size(); ++i) {
        std::cout << i + 1 << ". " << tasks[i].name;
        if(tasks[i].completed) std::cout << " [Completed]";
        std::cout << "\n";
    }
}

void saveTasks(const std::vector<Task>& tasks, const std::string& filename) {
    std::ofstream outFile(filename);
    for(const auto& task : tasks) {
        outFile << task.name << "," << task.completed << "\n";
    }
    outFile.close();
}

void loadTasks(std::vector<Task>& tasks, const std::string& filename) {
    std::ifstream inFile(filename);
    if(!inFile) return;

    std::string line;
    while(std::getline(inFile, line)) {
        size_t commaPos = line.find(',');
        if(commaPos != std::string::npos) {
            std::string name = line.substr(0, commaPos);
            bool completed = line.substr(commaPos + 1) == "1";
            Task t(name);
            if(completed) t.markComplete();
            tasks.push_back(t);
        }
    }
    inFile.close();
}