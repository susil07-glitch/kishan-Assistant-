#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Structure for farm tasks
struct FarmTask {
    string description;
    string date;       // YYYY-MM-DD
    bool completed = false;
};

// Structure for plots (land parcels)
struct Plot {
    string name;
    float sizeKattha;
    string cropName;
    vector<FarmTask> tasks;
    float estimatedYield = 0.0f; // in kg
    float actualYield = 0.0f;    // in kg
};

// Structure for farm records including expenses and income
struct FarmRecord {
    vector<Plot> plots;
    float totalExpenses = 0.0f;
    float totalIncome = 0.0f;
};

// Global farm record object
FarmRecord farmRecord;

// Function prototypes
void addPlot();
void listPlots();
void addTaskToPlot();
void markTaskComplete();
void logExpense();
void logIncome();
void showFarmSummary();

int farmManagement() {
    int choice;

    do {
        cout << "\n--- Farm Management Menu ---\n";
        cout << "1.🚜 Add New Plot🚜\n";
        cout << "2. List All Plots\n";
        cout << "3. Add Task to Plot\n";
        cout << "4. Mark Task as Complete\n";
        cout << "5. Log Expense\n";
        cout << "6. Log Income\n";
        cout << "7. Show Farm Summary\n";
        cout << "0. Exit Farm Management\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(); // consume newline

        switch (choice) {
            case 1: addPlot(); break;
            case 2: listPlots(); break;
            case 3: addTaskToPlot(); break;
            case 4: markTaskComplete(); break;
            case 5: logExpense(); break;
            case 6: logIncome(); break;
            case 7: showFarmSummary(); break;
            case 0: cout << "Exiting Farm Management...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

}




void addPlot() {
    Plot p;
    cout << "Enter plot name: ";
    getline(cin, p.name);

    cout << "Enter plot size (in kattha): ";
    cin >> p.sizeKattha;
    cin.ignore();

    cout << "Enter crop name planted: ";
    getline(cin, p.cropName);

    cout << "Enter estimated yield (kg): ";
    cin >> p.estimatedYield;
    cin.ignore();

    farmRecord.plots.push_back(p);
    cout << "Plot added successfully.\n";
}



void listPlots() {
    if (farmRecord.plots.empty()) {
        cout << "No plots found.\n";
        return;
    }

    cout << "\nYour Plots:\n";
    for (size_t i = 0; i < farmRecord.plots.size(); ++i) {
        const Plot &p = farmRecord.plots[i];
        cout << i + 1 << ". " << p.name << " (" << p.sizeKattha << " kattha), Crop: " << p.cropName
             << ", Est. Yield: " << p.estimatedYield << " kg"
             << ", Actual Yield: " << p.actualYield << " kg\n";

        if (!p.tasks.empty()) {
            cout << "  Tasks:\n";
            for (size_t j = 0; j < p.tasks.size(); ++j) {
                const FarmTask &t = p.tasks[j];
                cout << "    " << j + 1 << ". [" << (t.completed ? "X" : " ") << "] "
                     << t.description << " on " << t.date << "\n";
            }
        }
    }
}

void addTaskToPlot() {
    if (farmRecord.plots.empty()) {
        cout << "No plots available. Add a plot first.\n";
        return;
    }

    listPlots();
    cout << "Select plot number to add task: ";
    size_t plotIndex;
    cin >> plotIndex;
    cin.ignore();

    if (plotIndex == 0 || plotIndex > farmRecord.plots.size()) {
        cout << "Invalid plot number.\n";
        return;
    }

    FarmTask task;
    cout << "Enter task description: ";
    getline(cin, task.description);

    cout << "Enter task date (YYYY-MM-DD): ";
    getline(cin, task.date);

    farmRecord.plots[plotIndex - 1].tasks.push_back(task);
    cout << "Task added successfully.\n";
}

void markTaskComplete() {
    if (farmRecord.plots.empty()) {
        cout << "No plots available.\n";
        return;
    }

    listPlots();
    cout << "Select plot number to update task: ";
    size_t plotIndex;
    cin >> plotIndex;
    cin.ignore();

    if (plotIndex == 0 || plotIndex > farmRecord.plots.size()) {
        cout << "Invalid plot number.\n";
        return;
    }

    Plot &p = farmRecord.plots[plotIndex - 1];

    if (p.tasks.empty()) {
        cout << "No tasks available for this plot.\n";
        return;
    }

    cout << "Select task number to mark complete: ";
    size_t taskIndex;
    cin >> taskIndex;
    cin.ignore();

    if (taskIndex == 0 || taskIndex > p.tasks.size()) {
        cout << "Invalid task number.\n";
        return;
    }

    p.tasks[taskIndex - 1].completed = true;
    cout << "Task marked as complete.\n";
}

void logExpense() {
    float amount;
    cout << "Enter expense amount (NPR): ";
    cin >> amount;
    cin.ignore();

    farmRecord.totalExpenses += amount;
    cout << "Expense logged.\n";
}

void logIncome() {
    float amount;
    cout << "Enter income amount (NPR): ";
    cin >> amount;
    cin.ignore();

    farmRecord.totalIncome += amount;
    cout << "Income logged.\n";
}

void showFarmSummary() {
    cout << fixed << setprecision(2);
    cout << "\n--- Farm Summary ---\n";
    cout << "Total Plots: " << farmRecord.plots.size() << "\n";
    cout << "Total Expenses: NPR " << farmRecord.totalExpenses << "\n";
    cout << "Total Income: NPR " << farmRecord.totalIncome << "\n";
    cout << "Net Profit: NPR " << (farmRecord.totalIncome - farmRecord.totalExpenses) << "\n";
}
