#include <iostream>
#include <string>
#include <limits>

using namespace std;

// Structure for storing student information
struct Node {
    int id;
    string name;
    string department;
    int year;
    float gpa;

    Node* next;
    Node* prev;
};

// Global pointers
Node* head = nullptr;
Node* tail = nullptr;

// Function to count students
int countStudents() {
    int count = 0;
    Node* current = head;

    while (current != nullptr) {
        count++;
        current = current->next;
    }

    return count;
}

// Function to search for a student by ID
Node* searchStudent(int id) {
    Node* current = head;

    while (current != nullptr) {
        if (current->id == id) {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

// Function to create a new student node
Node* createStudentNode() {
    int id;

    cout << "Enter Student ID: ";
    cin >> id;

    // Check for duplicate ID
    if (searchStudent(id) != nullptr) {
        cout << "Error: Student ID already exists!\\n";
        return nullptr;
    }

    Node* newNode = new Node;
    newNode->id = id;

    cin.ignore(numeric_limits<streamsize>::max(), '\\n');

    cout << "Enter Student Name: ";
    getline(cin, newNode->name);

    cout << "Enter Department: ";
    getline(cin, newNode->department);

    cout << "Enter Year: ";
    cin >> newNode->year;

    cout << "Enter GPA: ";
    cin >> newNode->gpa;

    newNode->next = nullptr;
    newNode->prev = nullptr;

    return newNode;
}

// Function to add a student at the beginning
void addAtBeginning() {
    Node* newNode = createStudentNode();

    if (newNode == nullptr) {
        return;
    }

    if (head == nullptr) {
        head = tail = newNode;
    }
    else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    cout << "Student added successfully!\\n";
}

// Function to add a student at the end
void addAtEnd() {
    Node* newNode = createStudentNode();

    if (newNode == nullptr) {
        return;
    }

    if (head == nullptr) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    cout << "Student added successfully!\\n";
}

// Function to insert a student at a specific position
void insertAtPosition() {
    int position;

    cout << "Enter position: ";
    cin >> position;

    int total = countStudents();

    if (position < 1 || position > total + 1) {
        cout << "Invalid position!\\n";
        return;
    }

    if (position == 1) {
        addAtBeginning();
        return;
    }

    if (position == total + 1) {
        addAtEnd();
        return;
    }

    Node* newNode = createStudentNode();

    if (newNode == nullptr) {
        return;
    }

    Node* current = head;

    for (int i = 1; i < position - 1; i++) {
        current = current->next;
    }

    newNode->next = current->next;
    newNode->prev = current;

    current->next->prev = newNode;
    current->next = newNode;

    cout << "Student inserted successfully!\\n";
}

// Function to display students from beginning to end
void displayForward() {
    if (head == nullptr) {
        cout << "No student records found!\\n";
        return;
    }

    Node* current = head;

    cout << "\\n===== STUDENT RECORDS (FORWARD) =====\\n";

    while (current != nullptr) {
        cout << "\\nStudent ID: " << current->id;
        cout << "\\nName: " << current->name;
        cout << "\\nDepartment: " << current->department;
        cout << "\\nYear: " << current->year;
        cout << "\\nGPA: " << current->gpa;
        cout << "\\n--------------------------------\\n";

        current = current->next;
    }
}

// Function to display students from end to beginning
void displayBackward() {
    if (tail == nullptr) {
        cout << "No student records found!\\n";
        return;
    }

    Node* current = tail;

    cout << "\\n===== STUDENT RECORDS (BACKWARD) =====\\n";
while (current != nullptr) {
        cout << "\\nStudent ID: " << current->id;
        cout << "\\nName: " << current->name;
        cout << "\\nDepartment: " << current->department;
        cout << "\\nYear: " << current->year;
        cout << "\\nGPA: " << current->gpa;
        cout << "\\n--------------------------------\\n";

        current = current->prev;
    }
}

// Function to search and display a student
void searchByID() {
    int id;

    cout << "Enter Student ID to search: ";
    cin >> id;

    Node* student = searchStudent(id);

    if (student == nullptr) {
        cout << "Student not found!\\n";
    }
    else {
        cout << "\\nStudent Found!\\n";
        cout << "ID: " << student->id << endl;
        cout << "Name: " << student->name << endl;
        cout << "Department: " << student->department << endl;
        cout << "Year: " << student->year << endl;
        cout << "GPA: " << student->gpa << endl;
    }
}

// Function to update student information
void updateStudent() {
    int id;

    cout << "Enter Student ID to update: ";
    cin >> id;

    Node* student = searchStudent(id);

    if (student == nullptr) {
        cout << "Student not found!\\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\\n');

    cout << "Enter New Name: ";
    getline(cin, student->name);

    cout << "Enter New Department: ";
    getline(cin, student->department);

    cout << "Enter New Year: ";
    cin >> student->year;

    cout << "Enter New GPA: ";
    cin >> student->gpa;

    cout << "Student updated successfully!\\n";
}

// Function to delete a student by ID
void deleteStudent() {
    int id;

    cout << "Enter Student ID to delete: ";
    cin >> id;

    Node* current = searchStudent(id);

    if (current == nullptr) {
        cout << "Student not found!\\n";
        return;
    }

    // If the node is the first node
    if (current == head) {
        head = current->next;
    }
    else {
        current->prev->next = current->next;
    }

    // If the node is the last node
    if (current == tail) {
        tail = current->prev;
    }
    else {
        current->next->prev = current->prev;
    }

    delete current;

    cout << "Student deleted successfully!\\n";
}

// Function to display the total number of students
void displayStudentCount() {
    cout << "Total Students: " << countStudents() << endl;
}

// Function to clear the entire linked list
void clearList() {
    Node* current = head;

    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    head = nullptr;
    tail = nullptr;
}

// Main function
int main() {
    int choice;

    do {
        cout << "\\n====================================\\n";
        cout << "       STUDENT MANAGEMENT SYSTEM     \\n";
        cout << "====================================\\n";

        cout << "1. Add Student at Beginning\\n";
        cout << "2. Add Student at End\\n";
        cout << "3. Insert Student at Position\\n";
        cout << "4. Display Students (Head to Tail)\\n";
        cout << "5. Display Students (Tail to Head)\\n";
        cout << "6. Search Student by ID\\n";
        cout << "7. Update Student Information\\n";
        cout << "8. Delete Student by ID\\n";
        cout << "9. Count Total Students\\n";
        cout << "10. Check Duplicate Student ID\\n";
        cout << "0. Exit\\n";

        cout << "====================================\\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                addAtBeginning();
                break;

            case 2:
                addAtEnd();
                break;

            case 3:
                insertAtPosition();
                break;

            case 4:
                displayForward();
                break;

            case 5:
                displayBackward();
                break;

            case 6:
                searchByID();
                break;
case 7:
                updateStudent();
                break;

            case 8:
                deleteStudent();
                break;

            case 9:
                displayStudentCount();
                break;

            case 10: {
                int id;

                cout << "Enter Student ID: ";
                cin >> id;

                if (searchStudent(id) != nullptr) {
                    cout << "Duplicate ID! Student already exists.\\n";
                }
                else {
                    cout << "ID is available.\\n";
                }

                break;
            }

            case 0:
                clearList();
                cout << "Program exited successfully!\\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\\n";
        }

    } while (choice != 0);

    return 0;
}
