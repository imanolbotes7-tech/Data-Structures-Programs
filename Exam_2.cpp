#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

struct PatientNode {
    int patientID;
    string fullName;
    int triageLevel;
    PatientNode* next;
};

class PatientList {
private:
    PatientNode* head;
    PatientNode* tail;

public:
    PatientList() {
        head = NULL;
        tail = NULL;
    }

    ~PatientList() {
        PatientNode* curr = head;
        while (curr != NULL) {
            PatientNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
        head = NULL;
        tail = NULL;
    }


    int checkID(int id) {
        PatientNode* curr = head;
        while (curr != NULL) {
            if (curr->patientID == id) {
                return 1;
            }
            curr = curr->next;
        }
        return 0;
    }

    void admitPatient(int id, string name, int triage) {
        if (checkID(id) == 1) {
            gotoxy(35, 16);
            cout << "Error: Patient ID already exists.\n";
            return;
        }

        if (triage < 1 || triage > 3) {
            gotoxy(35, 16);
            cout << "Error: Invalid triage level. Must be 1, 2, or 3.\n";
            return;
        }

        PatientNode* temp = new PatientNode;
        temp->patientID = id;
        temp->fullName = name;
        temp->triageLevel = triage;
        temp->next = NULL;

        switch (triage) {
        case 1:
            temp->next = head;
            head = temp;
            if (tail == NULL) {
                tail = temp;
            }
            gotoxy(35, 16);
            cout << "Critical patient admitted.\n";
            break;

        case 2:
        case 3:
            if (tail == NULL) {
                head = temp;
                tail = temp;
                gotoxy(35, 16);
                cout << "Patient admitted.\n";
                break;
            }

            tail->next = temp;
            tail = temp;
            gotoxy(35, 16);
            cout << "Patient admitted.\n";
            break;

        default:
            delete temp;
            break;
        }
    }

    void dischargePatient(int id) {
        if (head == NULL) {
            gotoxy(35, 13);
            cout << "Error: Waiting list is empty.\n";
            return;
        }

        if (head->patientID == id) {
            PatientNode* del = head;
            head = head->next;
            if (head == NULL) {
                tail = NULL;
            }
            delete del;
            gotoxy(35, 13);
            cout << "Patient discharged.\n";
            return;
        }

        PatientNode* prev = head;
        PatientNode* curr = head->next;

        while (curr != NULL) {
            if (curr->patientID == id) {
                prev->next = curr->next;
                if (curr == tail) {
                    tail = prev;
                }
                delete curr;
                gotoxy(35, 13);
                cout << "Patient discharged.\n";
                return;
            }
            prev = curr;
            curr = curr->next;
        }

        gotoxy(35, 13);
        cout << "Error: Patient ID not found.\n";
    }

    int countByTriage(int level) {
        int count = 0;
        PatientNode* curr = head;

        while (curr != NULL) {
            if (curr->triageLevel == level) {
                count++;
            }
            curr = curr->next;
        }

        return count;
    }

    void displayByTriage(int level) {
        if (level < 1 || level > 3) {
            gotoxy(35, 13);
            cout << "Error: Invalid triage level.\n";
            return;
        }

        if (head == NULL) {
            gotoxy(35, 13);
            cout << "Error: No patients in the waiting list.\n";
            return;
        }

        system("cls");
        int y = 5;

        gotoxy(35, y);
        cout << "Patients with triage level " << level << ":";
        y = y + 2;

        PatientNode* curr = head;
        int position = 1;

        while (curr != NULL) {
            if (curr->triageLevel == level) {
                string triageName = "Standard";
                if (level == 1) {
                    triageName = "Critical";
                }
                if (level == 2) {
                    triageName = "Urgent";
                }

                gotoxy(35, y);
                cout << position << ". [ID: " << curr->patientID << "] "
                    << curr->fullName << " (Triage: " << curr->triageLevel
                    << " - " << triageName << ")";
                position++;
                y++;
            }

            curr = curr->next;
        }

        if (position == 1) {
            gotoxy(35, y);
            cout << "No patients found for this triage level.";
            y++;
        }

        gotoxy(35, y + 2);
        system("pause");
    }
};

void menu() {
    system("cls");
    gotoxy(40, 5);
    cout << "Patient Waiting List";
    gotoxy(40, 7);
    cout << "1. Admit patient";
    gotoxy(40, 8);
    cout << "2. Discharge patient";
    gotoxy(40, 9);
    cout << "3. Count patients by triage level";
    gotoxy(40, 10);
    cout << "4. Exit";
    gotoxy(40, 12);
    cout << "Enter your choice: ";
}

int main() {
    PatientList patients;
    int choice;

    do {
        menu();
        cin >> choice;

        switch (choice) {
        case 1: {
            system("cls");
            int id;
            int triage;
            string name;

            gotoxy(35, 8);
            cout << "Enter patient ID: ";
            cin >> id;
            cin.ignore(1000, '\n');
            gotoxy(35, 10);
            cout << "Enter patient name: ";
            getline(cin, name);
            gotoxy(35, 12);
            cout << "Enter triage level (1 = Critical, 2 = Urgent, 3 = Standard): ";
            cin >> triage;

            patients.admitPatient(id, name, triage);
            gotoxy(35, 18);
            system("pause");
            break;
        }

        case 2: {
            system("cls");
            int id;
            gotoxy(35, 10);
            cout << "Enter patient ID to discharge: ";
            cin >> id;
            patients.dischargePatient(id);
            gotoxy(35, 15);
            system("pause");
            break;
        }

        case 3: {
            system("cls");
            int level;
            gotoxy(35, 10);
            cout << "Enter triage level to count: ";
            cin >> level;
            gotoxy(35, 12);
            cout << "Patients waiting: " << patients.countByTriage(level) << "\n";
            patients.displayByTriage(level);
            gotoxy(35, 20);
            system("pause");
            break;
        }

        case 4:
            system("cls");
            gotoxy(45, 12);
            cout << "Exiting.\n";
            break;

        default:
            gotoxy(40, 14);
            cout << "Invalid choice.\n";
            gotoxy(40, 16);
            system("pause");
            break;
        }
    } while (choice != 4);

    return 0;
}