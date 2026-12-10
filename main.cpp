#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Base Class
class Person {
protected:
    string name;
    int age;

public:
    Person(string n, int a) {
        name = n;
        age = a;
    }

    void displayInfo() {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
    }
};

// Emergency Case Class
class EmergencyCase : public Person {
private:
    int caseID;
    string emergencyType;
    string priority;
    string status;

public:
    EmergencyCase(int id, string n, int a,
                  string type, string p)
        : Person(n, a) {
        caseID = id;
        emergencyType = type;
        priority = p;
        status = "Pending";
    }

    int getID() {
        return caseID;
    }

    string getPriority() {
        return priority;
    }

    void updateStatus(string newStatus) {
        status = newStatus;
    }

    void displayCase() {
        cout << "\n----------------------\n";
        cout << "Case ID: " << caseID << endl;
        displayInfo();
        cout << "Emergency Type: " << emergencyType << endl;
        cout << "Priority: " << priority << endl;
        cout << "Status: " << status << endl;
        cout << "----------------------\n";
    }
};

// Emergency Management System
class EmergencySystem {
private:
    vector<EmergencyCase> cases;

public:

    // Add New Case
    void addCase() {
        int id, age;
        string name, type, priority;

        cout << "Enter Case ID: ";
        cin >> id;

        for (auto &c : cases) {
            if (c.getID() == id) {
                cout << "ID Already Exists!\n";
                return;
            }
        }

        cin.ignore();

        cout << "Enter Patient Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();

        cout << "Enter Emergency Type: ";
        getline(cin, type);

        cout << "Enter Priority (Critical/High/Normal): ";
        cin >> priority;

        cases.push_back(
            EmergencyCase(id, name, age, type, priority)
        );

        cout << "\nCase Added Successfully!\n";
    }

    // Display All Cases
    void displayCases() {
        if (cases.empty()) {
            cout << "\nNo Cases Available.\n";
            return;
        }

        for (auto &c : cases) {
            c.displayCase();
        }
    }

    // Search Case
    void searchCase() {
        int id;

        cout << "Enter Case ID: ";
        cin >> id;

        for (auto &c : cases) {
            if (c.getID() == id) {
                c.displayCase();
                return;
            }
        }

        cout << "Case Not Found.\n";
    }

    // Update Case Status
    void updateCase() {
        int id;
        string newStatus;

        cout << "Enter Case ID: ";
        cin >> id;

        for (auto &c : cases) {
            if (c.getID() == id) {
                cout << "Enter New Status: ";
                cin >> newStatus;

                c.updateStatus(newStatus);

                cout << "Status Updated Successfully!\n";
                return;
            }
        }

        cout << "Case Not Found.\n";
    }

    // Delete Case
    void deleteCase() {
        int id;

        cout << "Enter Case ID: ";
        cin >> id;

        for (int i = 0; i < cases.size(); i++) {
            if (cases[i].getID() == id) {
                cases.erase(cases.begin() + i);
                cout << "Case Deleted Successfully!\n";
                return;
            }
        }

        cout << "Case Not Found.\n";
    }

    // Main Menu
    void showMenu() {
        int choice;

        do {
            cout << "\n===== EMERGENCY MANAGEMENT SYSTEM =====\n";
            cout << "1. Add New Case\n";
            cout << "2. Display All Cases\n";
            cout << "3. Search Case\n";
            cout << "4. Update Case Status\n";
            cout << "5. Delete Case\n";
            cout << "6. Exit\n";

            cout << "Choose an option: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    addCase();
                    break;

                case 2:
                    displayCases();
                    break;

                case 3:
                    searchCase();
                    break;

                case 4:
                    updateCase();
                    break;

                case 5:
                    deleteCase();
                    break;

                case 6:
                    cout << "Thank You!\n";
                    break;

                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 6);
    }
};

// Main Function
int main() {
    EmergencySystem system;

    system.showMenu();

    return 0;
}
