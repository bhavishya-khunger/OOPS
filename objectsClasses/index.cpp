#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Student {
    public:
        // attributes
        string name;
        int age;
        float *cgpa;

        // methods
        void study() {
            cout << name << " is studying." << endl;
        }

        void displayInfo() {
            cout << "Name: " << name << ", Age: " << age << endl;
        }

        // constructor
        Student() {
            this->name = "Unknown";
            this->age = 0;
            this->cgpa = nullptr;
        }

        Student(string n, int a, float cgpa) {
            this->name = n;
            this->age = a;
            this->cgpa = new float(cgpa);
        }

        Student (const Student& other) {
            this->name = other.name;
            this->age = other.age;
            this->cgpa = new float(*other.cgpa);
        }

        // Destructor
        ~Student() {
            delete this->cgpa;
            cout << this->name << " is being destroyed." << endl;
        }
};

int main() {
    Student s1;
    Student s2;

    s1.name = "Alice";
    s1.age = 20;
    s1.cgpa = new float(3.8);

    // using constructor to initialize s2
    s2 = Student(s1);
    s1.study();
    s2.study();

    return 0;
}