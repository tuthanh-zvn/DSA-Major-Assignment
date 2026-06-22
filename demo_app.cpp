#include <iostream>
#include <string>
#include <fstream>
#include <iomanip> // for std::setw, std::setprecision

#include <STLlike.hpp>

// =========================================================
// 1. STUDENT CLASS - DATA ENTITY
// =========================================================
class Student {
private:
    std::string student_id;
    std::string full_name;
    double grade_point_average;

public:
    Student();
    Student(std::string id, std::string name, double gpa);

    // Getters
    std::string get_student_id() const;
    std::string get_full_name() const;
    double get_grade_point_average() const;

    // Setters for Update functionality
    void set_full_name(const std::string& name);
    void set_grade_point_average(double gpa);

    void display_info() const;
};

// Definitions for Student class
Student::Student() : student_id(""), full_name(""), grade_point_average(0.0) {}
Student::Student(std::string id, std::string name, double gpa)
    : student_id(id), full_name(name), grade_point_average(gpa) {}

std::string Student::get_student_id() const { return student_id; }
std::string Student::get_full_name() const { return full_name; }
double Student::get_grade_point_average() const { return grade_point_average; }
void Student::set_full_name(const std::string& name) { full_name = name; }
void Student::set_grade_point_average(double gpa) { grade_point_average = gpa; }

void Student::display_info() const {
    std::cout << std::left << std::setw(15) << student_id
        << std::setw(25) << full_name
        << std::fixed << std::setprecision(2) << grade_point_average << std::endl;
}

// =========================================================
// 2. STUDENT_APP CLASS - LOGIC & INTERFACE
// =========================================================
class StudentApp {
private:
    STLlike::Map<std::string, Student> student_storage;

    // File handling is kept private to hide implementation details
    void auto_save(const std::string& file_path) const;
    void auto_load(const std::string& file_path);

public:
    void add_student();
    void update_student();
    void remove_student();
    void find_student() const;
    void display_all() const;

    // Main entry point that receives the filename from main()
    void run(const std::string& storage_file);
};

// File Logic Definitions
void StudentApp::auto_save(const std::string& file_path) const {
    std::ofstream out_file(file_path);
    if (out_file.is_open()) {
        for (auto const& student_node : student_storage) {
            out_file << student_node.get_student_id() << ","
                << student_node.get_full_name() << ","
                << student_node.get_grade_point_average() << "\n";
        }
        out_file.close();
    }
}

void StudentApp::auto_load(const std::string& file_path) {
    std::ifstream in_file(file_path);
    if (!in_file.is_open()) return;

    student_storage.clear();
    std::string id, name, gpa_str;
    while (std::getline(in_file, id, ',') &&
        std::getline(in_file, name, ',') &&
        std::getline(in_file, gpa_str)) {
        try {
            double gpa = std::stod(gpa_str);
            student_storage[id] = Student(id, name, gpa);
        }
        catch (...) { continue; }
    }
    in_file.close();
}

// Business Logic Definitions
void StudentApp::add_student() {
    std::string id, name; double gpa;
    std::cout << "Enter Student ID: "; std::cin >> id;
    std::cin.ignore();
    std::cout << "Enter Full Name: "; std::getline(std::cin, name);
    std::cout << "Enter GPA: "; std::cin >> gpa;
    auto it = student_storage.insert(Student(id, name, gpa));
    if (it == student_storage.end()) {
        std::cout << "=> Error: Student ID is already exists." << std::endl;
    }
    else {
        std::cout << "=> Student added successfully." << std::endl;
    }
}

void StudentApp::update_student() {
    std::string id;
    std::cout << "Enter Student ID to update: "; std::cin >> id;
    auto it = student_storage.find(id);
    if (it != student_storage.end()) {
        std::string name; double gpa;
        std::cin.ignore();
        std::cout << "New Name (Press Enter to keep current): "; std::getline(std::cin, name);
        if (!name.empty()) it->set_full_name(name);
        std::cout << "New GPA: "; std::cin >> gpa;
        it->set_grade_point_average(gpa);
        std::cout << "=> Information updated." << std::endl;
    }
    else {
        std::cout << "=> Error: Student ID not found." << std::endl;
    }
}

void StudentApp::remove_student() {
    std::string id; std::cout << "Enter Student ID to remove: "; std::cin >> id;
    if (student_storage.erase(id)) std::cout << "=> Student removed." << std::endl;
    else std::cout << "=> Error: Student ID not found." << std::endl;
}

void StudentApp::find_student() const {
    std::string id; std::cout << "Enter Student ID to find: "; std::cin >> id;
    auto it = student_storage.find(id);
    if (it != student_storage.end()) {
        std::cout << "\nMATCH FOUND:" << std::endl;
        it->display_info();
    }
    else std::cout << "=> No student found with that ID." << std::endl;
}

void StudentApp::display_all() const {
    if (student_storage.empty()) {
        std::cout << "=> The list is currently empty." << std::endl;
        return;
    }
    std::cout << "\n" << std::left << std::setw(15) << "ID"
        << std::setw(25) << "FULL NAME" << "GPA" << std::endl;
    std::cout << std::string(50, '-') << std::endl;
    for (auto const& student_node : student_storage) student_node.display_info();
    std::cout << std::string(50, '-') << std::endl;
    std::cout << "SUM: " << student_storage.size() << std::endl;
}

void StudentApp::run(const std::string& storage_file) {
    auto_load(storage_file);

    int choice;
    do {
        std::cout << "\n===== STUDENT MANAGEMENT SYSTEM =====" << std::endl;
        std::cout << "1. Display All Students" << std::endl;
        std::cout << "2. Add New Student" << std::endl;
        std::cout << "3. Update Student" << std::endl;
        std::cout << "4. Remove Student" << std::endl;
        std::cout << "5. Search by ID" << std::endl;
        std::cout << "0. Exit & Save" << std::endl;
        std::cout << "Selection: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
        case 1: display_all(); break;
        case 2: add_student(); break;
        case 3: update_student(); break;
        case 4: remove_student(); break;
        case 5: find_student(); break;
        case 0: std::cout << "Closing system..." << std::endl; break;
        default: std::cout << "Invalid selection!" << std::endl;
        }
    } while (choice != 0);

    auto_save(storage_file);
    std::cout << "Data synchronized to internal storage. Goodbye!" << std::endl;
}

// =========================================================
// 3. MAIN (FILENAME DEFINED HERE)
// =========================================================
int main() {
    // You define the storage file here; users won't see it.
    std::string database_file = "app_data.csv";

    StudentApp app;
    app.run(database_file);

    return 0;
}