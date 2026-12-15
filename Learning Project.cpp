#include <iostream>
#include <fstream>
using namespace std;

// ?? Profile Class (Composition)
class Profile {
public:
    string name, email;
    int id;

    void setData(string n, string e, int i) {
        name = n;
        email = e;
        id = i;
    }

    void showProfile() {
        cout << "Name: " << name << endl;
        cout << "Email: " << email << endl;
        cout << "ID: " << id << endl;
    }
};

// ?? Abstract User Class (Base class for all users)
class User {
public:
    Profile prof;

    virtual void inputData() = 0;     // pure virtual function
    virtual void displayData() = 0;
    virtual void saveToFile() = 0;

    virtual ~User() {}  // virtual destructor
};

// ?? Student Class
class Student : public User {
public:
    string course1, course2;

    void inputData() {
        cout << "Enter 2 courses you want to study:\n";
        cin>>course1;
        cin.ignore();
        cin>>course2;
        cin.ignore();
    }

    void displayData() {
        cout << "\n--- Student Dashboard ---\n";
        prof.showProfile();
        cout << "Courses: " << course1 << ", " << course2 << endl;
    }

    void saveToFile() {
        ofstream file(prof.name + "_Student.txt");
        file << "Role: Student\n";
        file << "Name: " << prof.name << "\n";
        file << "Email: " << prof.email << "\n";
        file << "ID: " << prof.id << "\n";
        file << "Courses: " << course1 << ", " << course2 << "\n";
        file.close();
    }
};

// ?? Teacher Class
class Teacher : public User {
public:
    string subject;

    void inputData() {
        cout << "Enter the subject you teach: ";
        getline(cin, subject);
    }

    void displayData() {
        cout << "\n--- Teacher Dashboard ---\n";
        prof.showProfile();
        cout << "Subject: " << subject << endl;
    }

    void saveToFile() {
        ofstream file(prof.name + "_Teacher.txt");
        file << "Role: Teacher\n";
        file << "Name: " << prof.name << "\n";
        file << "Email: " << prof.email << "\n";
        file << "ID: " << prof.id << "\n";
        file << "Subject: " << subject << "\n";
        file.close();
    }
};

// ?? Admin Class
class Admin : public User {
public:
    string role;

    void inputData() {
        cout << "Enter your admin role (e.g. Super Admin): ";
        getline(cin, role);
    }

    void displayData() {
        cout << "\n--- Admin Dashboard ---\n";
        prof.showProfile();
        cout << "Admin Role: " << role << endl;
    }

    void saveToFile() {
        ofstream file(prof.name + "_Admin.txt");
        file << "Role: Admin\n";
        file << "Name: " << prof.name << "\n";
        file << "Email: " << prof.email << "\n";
        file << "ID: " << prof.id << "\n";
        file << "Admin Role: " << role << "\n";
        file.close();
    }
};

// ?? Guest Class
class Guest : public User {
public:
    void inputData() {
        // Guests do not input extra data
    }

    void displayData() {
        cout << "\n--- Guest Dashboard ---\n";
        prof.showProfile();
        cout << "Access: Limited Access\n";
    }

    void saveToFile() {
        ofstream file(prof.name + "_Guest.txt");
        file << "Role: Guest\n";
        file << "Name: " << prof.name << "\n";
        file << "Email: " << prof.email << "\n";
        file << "ID: " << prof.id << "\n";
        file << "Access: Limited\n";
        file.close();
    }
};

// ?? Moderator Class
class Moderator : public User {
public:
    int flagsHandled;

    void inputData() {
        cout << "Enter number of flags you handled: ";
        cin >> flagsHandled;
        cin.ignore();
    }

    void displayData() {
        cout << "\n--- Moderator Dashboard ---\n";
        prof.showProfile();
        cout << "Flags Handled: " << flagsHandled << endl;
    }

    void saveToFile() {
        ofstream file(prof.name + "_Moderator.txt");
        file << "Role: Moderator\n";
        file << "Name: " << prof.name << "\n";
        file << "Email: " << prof.email << "\n";
        file << "ID: " << prof.id << "\n";
        file << "Flags Handled: " << flagsHandled << "\n";
        file.close();
    }
};

// ?? Main Function
int main() {
    cout << "=== Online Learning Platform ===\n";
    cout << "Choose your role:\n";
    cout << "1. Student\n2. Teacher\n3. Admin\n4. Guest\n5. Moderator\n";
    cout << "Enter choice: ";
    int choice;
    cin >> choice;
    cin.ignore();

    string name, email;
    int id;
    cout << "\nEnter your name: ";
    getline(cin, name);
    cout << "Enter your email: ";
    getline(cin, email);
    cout << "Enter your ID: ";
    cin >> id;
    cin.ignore();

    // Create profile
    Profile p;
    p.setData(name, email, id);

    // Create appropriate user
    User* user = nullptr;

    if (choice == 1) user = new Student();
    else if (choice == 2) user = new Teacher();
    else if (choice == 3) user = new Admin();
    else if (choice == 4) user = new Guest();
    else if (choice == 5) user = new Moderator();
    else {
        cout << "Invalid choice.\n";
        return 0;
    }

    user->prof = p;
    user->inputData();
    user->displayData();
    user->saveToFile();

    delete user;
    return 0;
}