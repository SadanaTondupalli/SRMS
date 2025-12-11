#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
using namespace std;

class Student {
public:
    int roll;
    char name[50];
    char dept[50];
    float cgpa;

    char email[50];
    char phone[20];
    char section[10];
    int year;

    void getData() {
        cout << "Enter Roll Number: ";
        cin >> roll;
        cin.ignore();

        cout << "Enter Name: ";
        cin.getline(name, 50);

        cout << "Enter Department: ";
        cin.getline(dept, 50);

        cout << "Enter Email: ";
        cin.getline(email, 50);

        cout << "Enter Phone Number: ";
        cin.getline(phone, 20);

        cout << "Enter Section (A/B/C etc): ";
        cin.getline(section, 10);

        cout << "Enter Year (1/2/3/4): ";
        cin >> year;

        do {
            cout << "Enter CGPA (0-10): ";
            cin >> cgpa;
            if (cgpa < 0 || cgpa > 10)
                cout << "Invalid! Please enter between 0 and 10.\n";
        } while (cgpa < 0 || cgpa > 10);
    }

    void showData() {
        cout << "\nRoll Number : " << roll
             << "\nName        : " << name
             << "\nDepartment  : " << dept
             << "\nEmail       : " << email
             << "\nPhone       : " << phone
             << "\nSection     : " << section
             << "\nYear        : " << year
             << "\nCGPA        : " << cgpa << "\n";
    }

    int getRoll() { return roll; }
};

void seedData();
void addStudent();
void displayStudents();
void searchByRoll();
void searchByName();
void deleteStudent();
void modifyStudent();

int main() {
    system("Color 0B");  // Aqua color

    seedData();  // Load sample students if file empty

    int choice;

    while (true) {
        cout << "\n==============================================";
        cout << "\n      STUDENT RECORD MANAGEMENT SYSTEM";
        cout << "\n==============================================";
        cout << "\n1. Add Student";
        cout << "\n2. Display All Students";
        cout << "\n3. Search Student by Roll Number";
        cout << "\n4. Search Student by Name";
        cout << "\n5. Modify Student Record";
        cout << "\n6. Delete Student";
        cout << "\n7. Exit";
        cout << "\n==============================================";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: addStudent(); break;
        case 2: displayStudents(); break;
        case 3: searchByRoll(); break;
        case 4: searchByName(); break;
        case 5: modifyStudent(); break;
        case 6: deleteStudent(); break;
        case 7: return 0;
        default: cout << "\nInvalid Choice!\n";
        }
    }
}

// -----------------------------------------------------------
// Insert sample students only once
// -----------------------------------------------------------
void seedData() {
    ifstream fin("student.dat", ios::binary);

    if (fin.peek() != ifstream::traits_type::eof()) {
        fin.close();
        return; // File already has data
    }
    fin.close();

    Student s;
    ofstream fout("student.dat", ios::binary);

    // Student 1
    s.roll = 101;
    strcpy(s.name, "Arjun R");
    strcpy(s.dept, "CSE");
    strcpy(s.email, "arjun@example.com");
    strcpy(s.phone, "9876543210");
    strcpy(s.section, "A");
    s.year = 2;
    s.cgpa = 8.7;
    fout.write((char*)&s, sizeof(s));

    // Student 2
    s.roll = 102;
    strcpy(s.name, "Sneha K");
    strcpy(s.dept, "ECE");
    strcpy(s.email, "sneha@example.com");
    strcpy(s.phone, "9876501234");
    strcpy(s.section, "B");
    s.year = 3;
    s.cgpa = 9.1;
    fout.write((char*)&s, sizeof(s));

    // Student 3
    s.roll = 103;
    strcpy(s.name, "Ravi Teja");
    strcpy(s.dept, "MECH");
    strcpy(s.email, "ravi@example.com");
    strcpy(s.phone, "9812345678");
    strcpy(s.section, "C");
    s.year = 1;
    s.cgpa = 7.9;
    fout.write((char*)&s, sizeof(s));

    fout.close();
}

// -----------------------------------------------------------
// Add Student
// -----------------------------------------------------------
void addStudent() {
    Student s;
    cin.ignore();
    s.getData();

    ofstream fout("student.dat", ios::binary | ios::app);
    fout.write((char*)&s, sizeof(s));
    fout.close();

    cout << "\nRecord Added Successfully!\n";
}

// -----------------------------------------------------------
// Display All Students
// -----------------------------------------------------------
void displayStudents() {
    Student s;
    ifstream fin("student.dat", ios::binary);

    cout << "\n========== ALL STUDENT RECORDS ==========\n";

    while (fin.read((char*)&s, sizeof(s))) {
        s.showData();
        cout << "--------------------------------------\n";
    }

    fin.close();
}

// -----------------------------------------------------------
// Search by Roll Number
// -----------------------------------------------------------
void searchByRoll() {
    int rollNo;
    cout << "Enter Roll Number to Search: ";
    cin >> rollNo;

    Student s;
    ifstream fin("student.dat", ios::binary);
    bool found = false;

    while (fin.read((char*)&s, sizeof(s))) {
        if (s.getRoll() == rollNo) {
            cout << "\nRecord Found:\n";
            s.showData();
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\nRecord Not Found!\n";

    fin.close();
}

// -----------------------------------------------------------
// Search by Name
// -----------------------------------------------------------
void searchByName() {
    char searchName[50];
    cout << "Enter Name to Search: ";
    cin.ignore();
    cin.getline(searchName, 50);

    Student s;
    ifstream fin("student.dat", ios::binary);
    bool found = false;

    while (fin.read((char*)&s, sizeof(s))) {
#ifdef _WIN32
        if (strcmpi(s.name, searchName) == 0)
#else
        if (strcasecmp(s.name, searchName) == 0)
#endif
        {
            cout << "\nRecord Found:\n";
            s.showData();
            found = true;
        }
    }

    if (!found)
        cout << "\nRecord Not Found!\n";

    fin.close();
}

// -----------------------------------------------------------
// Delete Student
// -----------------------------------------------------------
void deleteStudent() {
    int rollNo;
    cout << "Enter Roll Number to Delete: ";
    cin >> rollNo;

    Student s;
    ifstream fin("student.dat", ios::binary);
    ofstream fout("temp.dat", ios::binary);

    bool deleted = false;

    while (fin.read((char*)&s, sizeof(s))) {
        if (s.getRoll() != rollNo)
            fout.write((char*)&s, sizeof(s));
        else
            deleted = true;
    }

    fin.close();
    fout.close();

    remove("student.dat");
    rename("temp.dat", "student.dat");

    if (deleted)
        cout << "\nRecord Deleted Successfully!\n";
    else
        cout << "\nRecord Not Found!\n";
}

// -----------------------------------------------------------
// Modify Student
// -----------------------------------------------------------
void modifyStudent() {
    int rollNo;
    cout << "Enter Roll Number to Modify: ";
    cin >> rollNo;

    Student s;
    fstream file("student.dat", ios::in | ios::out | ios::binary);
    bool found = false;

    while (!file.eof()) {
        int pos = file.tellg();

        if (file.read((char*)&s, sizeof(s))) {
            if (s.getRoll() == rollNo) {
                cout << "\nExisting Record:\n";
                s.showData();

                cin.ignore();
                cout << "\nEnter New Details:\n";
                s.getData();

                file.seekp(pos);
                file.write((char*)&s, sizeof(s));

                cout << "\nRecord Updated Successfully!\n";
                found = true;
                break;
            }
        }
    }

    if (!found)
        cout << "\nRecord Not Found!\n";

    file.close();
}


