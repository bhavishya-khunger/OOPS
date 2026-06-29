# C++ OOP Challenge: Library Management System

## Objective

Build a **Library Management System** in C++ that demonstrates your understanding of:

* Encapsulation
* Inheritance
* Function Overriding
* Runtime Polymorphism
* Constructors & Destructors
* Access Specifiers
* Dynamic Memory Allocation

---

# Requirements

## 1. Base Class: `LibraryItem`

### Private Data Members

* `itemId`
* `title`
* `author`
* `isIssued`

### Public Member Functions

* Constructors
* Getters
* Setters (only where necessary)
* `issueItem()`
* `returnItem()`
* `virtual void displayInfo()`
* `virtual double calculateFine(int lateDays)`

---

## 2. Derived Class: `Book`

### Additional Members

* `genre`
* `pages`

### Fine Policy

* ₹2 per late day

Override:

* `displayInfo()`
* `calculateFine()`

---

## 3. Derived Class: `Magazine`

### Additional Members

* `issueNumber`
* `month`

### Fine Policy

* ₹1 per late day

Override:

* `displayInfo()`
* `calculateFine()`

---

## 4. Derived Class: `ResearchPaper`

### Additional Members

* `conferenceName`
* `publicationYear`

### Rule

Research papers **cannot be issued**.

Override:

* `issueItem()`
* `displayInfo()`

---

# 5. Member Class

Represents a library member.

### Private Members

* `memberId`
* `name`
* `vector<LibraryItem*> borrowedItems`

### Public Functions

* `borrowItem()`
* `returnItem()`
* `displayBorrowedItems()`

### Constraint

A member can borrow **at most 5 items**.

---

# 6. Librarian Class

### Private Members

* `name`
* `employeeId`

### Public Functions

* `addItem()`
* `removeItem()`
* `displayAllItems()`
* `searchByTitle()`

---

# 7. Main Menu

```
1. Add Book
2. Add Magazine
3. Add Research Paper
4. Display Library
5. Borrow Item
6. Return Item
7. Search Item
8. Exit
```

---

# Mandatory OOP Concepts

## Encapsulation

* Keep all data members `private`.
* Expose only necessary public methods.

---

## Inheritance

```
LibraryItem
│
├── Book
├── Magazine
└── ResearchPaper
```

---

## Function Overriding

Override the following wherever applicable:

* `displayInfo()`
* `calculateFine()`
* `issueItem()`

---

## Runtime Polymorphism

Store all library items as:

```cpp
vector<LibraryItem*> library;
```

Use:

```cpp
item->displayInfo();
```

without checking the object type.

---

## Constructors

* Use constructor initialization lists.
* Initialize every data member properly.

---

## Destructor

The base class should have a **virtual destructor**.

---

## Access Specifiers

Use:

* `private`
* `protected`
* `public`

appropriately.

---

## `this` Pointer

Use the `this` pointer at least once where it makes sense.

---

# Bonus Tasks

## Bonus 1: Dynamic Memory

Instead of:

```cpp
Book b;
```

Use:

```cpp
LibraryItem* item = new Book(...);
```

Delete all allocated memory before exiting.

---

## Bonus 2: Item Type

Implement:

```cpp
virtual string getType();
```

Each derived class should return:

* `"Book"`
* `"Magazine"`
* `"Research Paper"`

without using `if-else`.

---

## Bonus 3: Search by ID

Allow searching for an item using its unique ID.

---

## Bonus 4: Fine Calculation

When returning an item:

* Ask the user for the number of late days.
* Display the calculated fine.

---

# Restrictions

* Do **not** use global variables.
* Do **not** make data members public.
* Do **not** use `friend`.
* Do **not** use `struct`.
* Do **not** use `dynamic_cast`.
* Do **not** put everything inside a single class.

---

# Expected Class Structure

```
LibraryItem
│
├── Book
├── Magazine
└── ResearchPaper

Member

Librarian

main()
```

---

# Evaluation Criteria

| Category                        |   Marks |
| ------------------------------- | ------: |
| Encapsulation                   |      10 |
| Inheritance Design              |      10 |
| OOP Principles                  |      10 |
| Runtime Polymorphism            |      10 |
| Constructor & Destructor Design |      10 |
| Memory Management               |      10 |
| Code Quality                    |      10 |
| Naming & Readability            |      10 |
| Placement Readiness             |      20 |
| **Total**                       | **100** |

---

# Deliverables

* Well-structured C++ source code.
* Meaningful comments where necessary.
* Clean class design.
* Proper use of OOP principles.
* No memory leaks.

---

## Interview-Level Expectations

By the time you finish this project, you should be comfortable with:

* Encapsulation
* Single Inheritance
* Function Overriding
* Runtime Polymorphism
* Virtual Functions
* Virtual Destructors
* Dynamic Memory Allocation
* Constructor Initialization Lists
* Proper Class Design

This project is designed to cover the majority of OOP concepts commonly tested in campus placement interviews.
