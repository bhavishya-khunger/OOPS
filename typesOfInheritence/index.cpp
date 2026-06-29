#include <iostream>
using namespace std;

// ===============================
// Base Class
// ===============================
class Animal {
public:
    Animal() { cout << "Animal Constructor\n"; }

    void eat() {
        cout << "Animal is eating\n";
    }
};

// ===============================
// 1. Single Inheritance
// ===============================
class Dog : public Animal {
public:
    Dog() { cout << "Dog Constructor\n"; }

    void bark() {
        cout << "Dog is barking\n";
    }
};

// ===============================
// 2. Multilevel Inheritance
// ===============================
class Puppy : public Dog {
public:
    Puppy() { cout << "Puppy Constructor\n"; }

    void play() {
        cout << "Puppy is playing\n";
    }
};

// ===============================
// 3. Hierarchical Inheritance
// ===============================
class Cat : public Animal {
public:
    void meow() {
        cout << "Cat is meowing\n";
    }
};

class Cow : public Animal {
public:
    void moo() {
        cout << "Cow is mooing\n";
    }
};

// ===============================
// 4. Multiple Inheritance
// ===============================
class Engine {
public:
    void startEngine() {
        cout << "Engine Started\n";
    }
};

class GPS {
public:
    void navigate() {
        cout << "Navigating...\n";
    }
};

class Car : public Engine, public GPS {
public:
    void drive() {
        cout << "Car is driving\n";
    }
};

// ===============================
// 5. Hybrid Inheritance
// (Combination of Multilevel +
// Multiple Inheritance)
// ===============================

class Person {
public:
    void speak() {
        cout << "Person is speaking\n";
    }
};

class Student : public Person {
public:
    void study() {
        cout << "Student is studying\n";
    }
};

class Employee {
public:
    void work() {
        cout << "Employee is working\n";
    }
};

class TeachingAssistant : public Student, public Employee {
public:
    void teach() {
        cout << "Teaching Assistant is teaching\n";
    }
};

// ===============================
// 6. Diamond Problem
// ===============================

class A {
public:
    void show() {
        cout << "Inside A\n";
    }
};

class B : virtual public A {};

class C : virtual public A {};

class D : public B, public C {};

// ===============================
// Main
// ===============================

int main() {

    cout << "========== Single Inheritance ==========\n";

    Dog d;
    d.eat();
    d.bark();

    cout << "\n========== Multilevel Inheritance ==========\n";

    Puppy p;
    p.eat();
    p.bark();
    p.play();

    cout << "\n========== Hierarchical Inheritance ==========\n";

    Cat cat;
    cat.eat();
    cat.meow();

    Cow cow;
    cow.eat();
    cow.moo();

    cout << "\n========== Multiple Inheritance ==========\n";

    Car car;
    car.startEngine();
    car.navigate();
    car.drive();

    cout << "\n========== Hybrid Inheritance ==========\n";

    TeachingAssistant ta;
    ta.speak();
    ta.study();
    ta.work();
    ta.teach();

    cout << "\n========== Diamond Problem (Solved Using Virtual Inheritance) ==========\n";

    D obj;
    obj.show();     // No ambiguity because of virtual inheritance

    return 0;
}