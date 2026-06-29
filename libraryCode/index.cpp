#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;


class LibraryItem {
private:
    int itemId;
    string title;
    string author;
    bool isIssued;

public:
    // Constructor using Member Initialization List
    LibraryItem(int id, const string& t, const string& a, bool issued = false)
        : itemId(id), title(t), author(a), isIssued(issued) {}

    // MANDATORY: Virtual Destructor guarantees derived destructors fire
    virtual ~LibraryItem() {}

    // --- Getters (Const Correct) ---
    int getItemId() const { return this->itemId; } // Explicit 'this->' pointer usage
    string getTitle() const { return this->title; }
    string getAuthor() const { return this->author; }
    bool getIsIssued() const { return this->isIssued; }

    // --- Setters ---
    void setTitle(const string& title) {
        this->title = title; // 'this' resolves parameter shadowing
    }
    void setAuthor(const string& author) {
        this->author = author;
    }

    // Returns bool to allow the Member class to verify success polymorphically
    virtual bool issueItem() {
        if (this->isIssued) {
            cout << " [!] Denial: '" << this->title << "' is already issued.\n";
            return false;
        }
        this->isIssued = true;
        return true;
    }

    virtual void returnItem() {
        this->isIssued = false;
    }

    virtual void displayInfo() const {
        cout << " ID: " << itemId << " | Title: " << title 
             << " | Author: " << author 
             << " | Status: " << (isIssued ? "Issued" : "Available");
    }

    // Pure Virtuals make this an Abstract Class (Cannot instantiate generic 'Item')
    virtual double calculateFine(int lateDays) const = 0;
    virtual string getType() const = 0; // Bonus 2: Solves type-checking without if-else
};

// ============================================================================
// 2. DERIVED CLASS: Book
// ============================================================================
class Book : public LibraryItem {
private:
    string genre;
    int pages;

public:
    Book(int id, const string& t, const string& a, const string& g, int p)
        : LibraryItem(id, t, a), genre(g), pages(p) {}

    void displayInfo() const override {
        LibraryItem::displayInfo();
        cout << " | Genre: " << genre << " | Pages: " << pages << "\n";
    }

    double calculateFine(int lateDays) const override {
        return lateDays * 2.0; // Policy: Rs. 2 / day
    }

    string getType() const override { return "Book"; }
};

// ============================================================================
// 3. DERIVED CLASS: Magazine
// ============================================================================
class Magazine : public LibraryItem {
private:
    int issueNumber;
    string month;

public:
    Magazine(int id, const string& t, const string& a, int issueNum, const string& m)
        : LibraryItem(id, t, a), issueNumber(issueNum), month(m) {}

    void displayInfo() const override {
        LibraryItem::displayInfo();
        cout << " | Issue #: " << issueNumber << " | Month: " << month << "\n";
    }

    double calculateFine(int lateDays) const override {
        return lateDays * 1.0; // Policy: Rs. 1 / day
    }

    string getType() const override { return "Magazine"; }
};

// ============================================================================
// 4. DERIVED CLASS: ResearchPaper
// ============================================================================
class ResearchPaper : public LibraryItem {
private:
    string conferenceName;
    int publicationYear;

public:
    ResearchPaper(int id, const string& t, const string& a, const string& conf, int year)
        : LibraryItem(id, t, a), conferenceName(conf), publicationYear(year) {}

    // Overridden to enforce the business rule
    bool issueItem() override {
        cout << " [!] Rule Restriction: Research Papers are reference-only and cannot be issued.\n";
        return false;
    }

    void displayInfo() const override {
        LibraryItem::displayInfo();
        cout << " | Conf: " << conferenceName << " | Year: " << publicationYear << "\n";
    }

    double calculateFine(int /*lateDays*/) const override {
        return 0.0; 
    }

    string getType() const override { return "Research Paper"; }
};

// ============================================================================
// 5. MEMBER CLASS
// ============================================================================
class Member {
private:
    int memberId;
    string name;
    vector<LibraryItem*> borrowedItems; // Holds observers; does not own heap memory

public:
    Member(int id, const string& n) : memberId(id), name(n) {}

    int getMemberId() const { return memberId; }
    string getName() const { return name; }

    void borrowItem(LibraryItem* item) {
        if (borrowedItems.size() >= 5) {
            cout << " [!] Limit Reached: " << name << " already holds 5 items.\n";
            return;
        }
        if (item == nullptr) return;

        // Runtime Polymorphism: If passed a ResearchPaper, its override returns false
        if (item->issueItem()) {
            borrowedItems.push_back(item);
            cout << " [+] Success: '" << item->getTitle() << "' issued to " << name << ".\n";
        }
    }

    void returnItem(LibraryItem* item, int lateDays) {
        if (item == nullptr) return;

        auto it = find(borrowedItems.begin(), borrowedItems.end(), item);
        if (it != borrowedItems.end()) {
            borrowedItems.erase(it);
            item->returnItem();
            
            double fine = item->calculateFine(lateDays); // Polymorphic fine dispatch
            cout << " [+] Return Processed for: '" << item->getTitle() << "'\n";
            if (fine > 0) {
                cout << "     Fine Calculated (" << lateDays << " days late): Rs. " << fine << "\n";
            }
        } else {
            cout << " [!] Error: " << name << " does not have this item borrowed.\n";
        }
    }

    void displayBorrowedItems() const {
        cout << "\n--- Account Ledger: " << name << " (ID: " << memberId << ") ---\n";
        if (borrowedItems.empty()) {
            cout << " (No items currently checked out)\n";
            return;
        }
        for (const auto* item : borrowedItems) {
            cout << " * [" << item->getType() << "] " << item->getTitle() << " (ID: " << item->getItemId() << ")\n";
        }
    }
};

// ============================================================================
// 6. LIBRARIAN CLASS (Repository Owner)
// ============================================================================
class Librarian {
private:
    string name;
    int employeeId;
    vector<LibraryItem*> library; // THE CENTRAL CATALOG

public:
    Librarian(const string& n, int id) : name(n), employeeId(id) {}

    // BONUS 1: Deterministic manual memory management
    ~Librarian() {
        for (LibraryItem* item : library) {
            delete item; // Invokes virtual destructor chain
        }
        library.clear();
    }

    void addItem(LibraryItem* item) {
        library.push_back(item);
        cout << " [+] Added to Catalog [" << item->getType() << "]: " << item->getTitle() << "\n";
    }

    void removeItem(int itemId) {
        for (auto it = library.begin(); it != library.end(); ++it) {
            if ((*it)->getItemId() == itemId) {
                if ((*it)->getIsIssued()) {
                    cout << " [!] Blocked: Cannot delete ID " << itemId << " as it is checked out.\n";
                    return;
                }
                cout << " [-] Deleted item: " << (*it)->getTitle() << "\n";
                delete *it; // Free heap memory
                library.erase(it);
                return;
            }
        }
        cout << " [!] Item ID " << itemId << " not found in catalog.\n";
    }

    void displayAllItems() const {
        cout << "\n===========================================================\n";
        cout << "              CENTRAL LIBRARY CATALOG                      \n";
        cout << "===========================================================\n";
        if (library.empty()) {
            cout << " Catalog is empty.\n";
            return;
        }
        for (const auto* item : library) {
            cout << "[" << item->getType() << "] ";
            item->displayInfo(); // Pure Runtime Polymorphism
        }
    }

    void searchByTitle(const string& query) const {
        bool found = false;
        cout << "\n--- Search Results for: '" << query << "' ---\n";
        for (const auto* item : library) {
            // Case-sensitive substring search
            if (item->getTitle().find(query) != string::npos) {
                item->displayInfo();
                found = true;
            }
        }
        if (!found) cout << " No matches found.\n";
    }

    // Bonus 3: Search by ID
    LibraryItem* searchById(int id) const {
        for (auto* item : library) {
            if (item->getItemId() == id) return item;
        }
        return nullptr;
    }
};

// --- Helper to safely flush cin buffer after integer reading ---
void clearInputBuffer() {
    if (cin.fail()) {
        cin.clear();
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ============================================================================
// 7. MAIN MENU CLI
// ============================================================================
int main() {
    Librarian admin("Sarah Connor", 9001);
    Member activeStudent(101, "Alex Mercer");

    // Pre-seeding catalog so interviewers can test "Display" immediately
    admin.addItem(new Book(1, "Clean Code", "Robert Martin", "Software", 464));
    admin.addItem(new Magazine(2, "NatGeo", "Editorial", 104, "April"));
    admin.addItem(new ResearchPaper(3, "Attention Is All You Need", "Vaswani et al.", "NeurIPS", 2017));

    int choice = 0;
    while (true) {
        cout << "\n+---------------------------------------+\n";
        cout << "|       LIBRARY MANAGEMENT SYSTEM       |\n";
        cout << "+---------------------------------------+\n";
        cout << " 1. Add Book\n 2. Add Magazine\n 3. Add Research Paper\n";
        cout << " 4. Display Library\n 5. Borrow Item\n 6. Return Item\n";
        cout << " 7. Search Item\n 8. Exit\n";
        cout << "Enter Choice: ";
        
        if (!(cin >> choice)) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (choice == 8) {
            cout << "Exiting system. Triggering Librarian RAII heap cleanup...\n";
            break; 
        }

        int id, pages, issueNum, year, lateDays;
        string title, author, genre, month, conf, query;

        switch (choice) {
            case 1:
                cout << "Enter ID: "; cin >> id; clearInputBuffer();
                cout << "Enter Title: "; getline(cin, title);
                cout << "Enter Author: "; getline(cin, author);
                cout << "Enter Genre: "; getline(cin, genre);
                cout << "Enter Pages: "; cin >> pages; clearInputBuffer();
                admin.addItem(new Book(id, title, author, genre, pages));
                break;

            case 2:
                cout << "Enter ID: "; cin >> id; clearInputBuffer();
                cout << "Enter Title: "; getline(cin, title);
                cout << "Enter Author: "; getline(cin, author);
                cout << "Enter Issue #: "; cin >> issueNum; clearInputBuffer();
                cout << "Enter Month: "; getline(cin, month);
                admin.addItem(new Magazine(id, title, author, issueNum, month));
                break;

            case 3:
                cout << "Enter ID: "; cin >> id; clearInputBuffer();
                cout << "Enter Title: "; getline(cin, title);
                cout << "Enter Author: "; getline(cin, author);
                cout << "Enter Conference: "; getline(cin, conf);
                cout << "Enter Year: "; cin >> year; clearInputBuffer();
                admin.addItem(new ResearchPaper(id, title, author, conf, year));
                break;

            case 4:
                admin.displayAllItems();
                activeStudent.displayBorrowedItems();
                break;

            case 5:
                cout << "Enter Item ID to borrow: "; cin >> id; clearInputBuffer();
                if (LibraryItem* target = admin.searchById(id)) {
                    activeStudent.borrowItem(target);
                } else {
                    cout << " [!] Catalog Error: Item ID " << id << " does not exist.\n";
                }
                break;

            case 6:
                cout << "Enter Item ID to return: "; cin >> id; clearInputBuffer();
                if (LibraryItem* target = admin.searchById(id)) {
                    if (target->getIsIssued()) {
                        cout << "Enter number of late days: "; cin >> lateDays; clearInputBuffer();
                        activeStudent.returnItem(target, lateDays);
                    } else {
                        cout << " [!] Denial: That item is not currently checked out.\n";
                    }
                } else {
                    cout << " [!] Catalog Error: Item ID " << id << " does not exist.\n";
                }
                break;

            case 7:
                cout << "Search by (1) ID or (2) Title? ";
                int sType; cin >> sType; clearInputBuffer();
                if (sType == 1) {
                    cout << "Enter ID: "; cin >> id; clearInputBuffer();
                    if (LibraryItem* res = admin.searchById(id)) {
                        cout << "\nFound: "; res->displayInfo(); cout << "\n";
                    } else {
                        cout << " [!] Item not found.\n";
                    }
                } else if (sType == 2) {
                    cout << "Enter Title keyword: "; getline(cin, query);
                    admin.searchByTitle(query);
                }
                break;

            default:
                cout << "Invalid Selection.\n";
        }
    }

    return 0;
} // admin.~Librarian() implicitly called here -> perfectly frees Book, Mag, and Paper heap allocs.