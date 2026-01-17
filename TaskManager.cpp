#include <iostream>
#include <string>
#include <stack>

using namespace std;

// Structure for a Task
struct Task {
    int id;
    string title;
    string priority;
    Task* next;

    Task(int i, string t, string p) : id(i), title(t), priority(p), next(nullptr) {}
};

// Structure to store History for Undo/Redo
struct HistoryNode {
    string actionType; // "CREATE", "UPDATE", "DELETE"
    Task taskData;
    HistoryNode* prev;
    HistoryNode* next;

    HistoryNode(string action, Task t) : actionType(action), taskData(t), prev(nullptr), next(nullptr) {}
};

class WorkspaceManager {
private:
    Task* head;
    stack<HistoryNode*> undoStack;
    stack<HistoryNode*> redoStack;

public:
    WorkspaceManager() : head(nullptr) {}

    //CRUD OPERATIONS

    void createTask(int id, string title, string priority, bool isUndoAction = false) {
        Task* newTask = new Task(id, title, priority);
        newTask->next = head;
        head = newTask;

        if (!isUndoAction) {
            undoStack.push(new HistoryNode("DELETE", *newTask)); // Undo of Create is Delete
            while(!redoStack.empty()) redoStack.pop(); // Clear redo on new action
        }
        cout << "Task '" << title << "' created successfully.\n";
    }

    void displayTasks() {
        if (!head) {
            cout << "\n[Workspace is empty]\n";
            return;
        }
        cout << "\n--- Current Workspace Tasks ---\n";
        Task* temp = head;
        while (temp) {
            cout << "ID: " << temp->id << " | Title: " << temp->title << " | Priority: " << temp->priority << endl;
            temp = temp->next;
        }
    }

    void deleteTask(int id, bool isUndoAction = false) {
        Task *temp = head, *prev = nullptr;

        while (temp != nullptr && temp->id != id) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == nullptr) {
            cout << "Task ID " << id << " not found.\n";
            return;
        }

        if (!isUndoAction) {
            undoStack.push(new HistoryNode("CREATE", *temp)); // Undo of Delete is Create
        }

        if (prev == nullptr) head = temp->next;
        else prev->next = temp->next;

        delete temp;
        cout << "Task " << id << " deleted.\n";
    }

    //UNDO/REDO LOGIC

    void undo() {
        if (undoStack.empty()) {
            cout << "Nothing to undo!\n";
            return;
        }

        HistoryNode* lastAction = undoStack.top();
        undoStack.pop();

        // Push to redo stack before performing undo
        if (lastAction->actionType == "DELETE") {
            redoStack.push(new HistoryNode("CREATE", lastAction->taskData));
            deleteTask(lastAction->taskData.id, true);
        } else {
            redoStack.push(new HistoryNode("DELETE", lastAction->taskData));
            createTask(lastAction->taskData.id, lastAction->taskData.title, lastAction->taskData.priority, true);
        }
        cout << "Undo successful!\n";
    }
};

int main() {
    WorkspaceManager myWork;
    int choice, id;
    string title, priority;

    do {
        cout << "\n1. Add Task\n2. View Tasks\n3. Delete Task\n4. Undo\n5. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter ID, Title, Priority: ";
                cin >> id >> title >> priority;
                myWork.createTask(id, title, priority);
                break;
            case 2:
                myWork.displayTasks();
                break;
            case 3:
                cout << "Enter ID to delete: ";
                cin >> id;
                myWork.deleteTask(id);
                break;
            case 4:
                myWork.undo();
                break;
        }
    } while (choice != 5);

    return 0;
}