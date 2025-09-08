#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
#include <algorithm>

// --- Forward Declarations ---
class Book;
class Student;
class Library;

// --- Helper Functions ---
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pressEnterToContinue() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}


// --- Book Class ---
// Represents a single book in the library
class Book {
public:
    std::string id;
    std::string title;
    std::string author;
    int totalQuantity;
    int issuedQuantity;

    // Default constructor
    Book() : totalQuantity(0), issuedQuantity(0) {}

    // Parameterized constructor
    Book(std::string id, std::string title, std::string author, int quantity)
        : id(id), title(title), author(author), totalQuantity(quantity), issuedQuantity(0) {}

    // Displays book details
    void display() const {
        std::cout << "  ID: " << id << "\n";
        std::cout << "  Title: " << title << "\n";
        std::cout << "  Author: " << author << "\n";
        std::cout << "  Available: " << (totalQuantity - issuedQuantity) << "/" << totalQuantity << "\n";
    }

    // Returns the number of available copies
    int getAvailableQuantity() const {
        return totalQuantity - issuedQuantity;
    }
};


// --- Student Class ---
// Represents a student member of the library
class Student {
public:
    std::string id;
    std::string name;
    std::vector<std::string> issuedBookIds;

    // Default constructor
    Student() {}

    // Parameterized constructor
    Student(std::string id, std::string name) : id(id), name(name) {}

    // Displays student details, including issued books
    void display() const {
        std::cout << "  ID: " << id << "\n";
        std::cout << "  Name: " << name << "\n";
        std::cout << "  Issued Books (" << issuedBookIds.size() << "):\n";
        if (issuedBookIds.empty()) {
            std::cout << "    - None\n";
        } else {
            for (const auto& bookId : issuedBookIds) {
                std::cout << "    - Book ID: " << bookId << "\n";
            }
        }
    }
};


// --- Library Class ---
// Manages all books, students, and operations
class Library {
private:
    std::vector<Book> books;
    std::vector<Student> students;
    const std::string books_file = "books.txt";
    const std::string students_file = "students.txt";

public:
    Library() {
        loadData();
    }

    ~Library() {
        saveData();
    }

    // --- Book Management ---
    void addBook();
    void displayAllBooks();
    Book* findBookById(const std::string& id);

    // --- Student Management ---
    void addStudent();
    void displayAllStudents();
    Student* findStudentById(const std::string& id);

    // --- Core Operations ---
    void issueBook();
    void returnBook();

    // --- Data Persistence ---
    void saveData();
    void loadData();
};

// --- Library Method Implementations ---

void Library::addBook() {
    clearScreen();
    std::cout << "--- Add New Book ---\n";
    std::string id, title, author;
    int quantity;

    std::cout << "Enter Book ID (e.g., B001): ";
    std::cin >> id;

    // Check if book ID already exists
    if (findBookById(id) != nullptr) {
        std::cout << "Error: A book with this ID already exists.\n";
        pressEnterToContinue();
        return;
    }

    std::cin.ignore(); // Consume the newline character
    std::cout << "Enter Title: ";
    std::getline(std::cin, title);
    std::cout << "Enter Author: ";
    std::getline(std::cin, author);
    std::cout << "Enter Quantity: ";
    std::cin >> quantity;

    if (std::cin.fail() || quantity < 1) {
        std::cout << "Invalid quantity. Please enter a positive number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        pressEnterToContinue();
        return;
    }

    books.emplace_back(id, title, author, quantity);
    std::cout << "\nBook added successfully!\n";
    pressEnterToContinue();
}

void Library::displayAllBooks() {
    clearScreen();
    std::cout << "--- Library Book Collection ---\n\n";
    if (books.empty()) {
        std::cout << "No books in the library.\n";
    } else {
        for (const auto& book : books) {
            book.display();
            std::cout << "-------------------------------------\n";
        }
    }
    pressEnterToContinue();
}

Book* Library::findBookById(const std::string& id) {
    for (auto& book : books) {
        if (book.id == id) {
            return &book;
        }
    }
    return nullptr;
}

void Library::addStudent() {
    clearScreen();
    std::cout << "--- Add New Student ---\n";
    std::string id, name;

    std::cout << "Enter Student ID (e.g., S001): ";
    std::cin >> id;

    if (findStudentById(id) != nullptr) {
        std::cout << "Error: A student with this ID already exists.\n";
        pressEnterToContinue();
        return;
    }

    std::cin.ignore();
    std::cout << "Enter Name: ";
    std::getline(std::cin, name);

    students.emplace_back(id, name);
    std::cout << "\nStudent added successfully!\n";
    pressEnterToContinue();
}

void Library::displayAllStudents() {
    clearScreen();
    std::cout << "--- Registered Students ---\n\n";
    if (students.empty()) {
        std::cout << "No students registered.\n";
    } else {
        for (const auto& student : students) {
            student.display();
            std::cout << "-------------------------------------\n";
        }
    }
    pressEnterToContinue();
}

Student* Library::findStudentById(const std::string& id) {
    for (auto& student : students) {
        if (student.id == id) {
            return &student;
        }
    }
    return nullptr;
}

void Library::issueBook() {
    clearScreen();
    std::cout << "--- Issue Book ---\n";
    std::string studentId, bookId;

    std::cout << "Enter Student ID: ";
    std::cin >> studentId;
    Student* student = findStudentById(studentId);
    if (student == nullptr) {
        std::cout << "Error: Student not found.\n";
        pressEnterToContinue();
        return;
    }

    std::cout << "Enter Book ID: ";
    std::cin >> bookId;
    Book* book = findBookById(bookId);
    if (book == nullptr) {
        std::cout << "Error: Book not found.\n";
        pressEnterToContinue();
        return;
    }

    if (book->getAvailableQuantity() < 1) {
        std::cout << "Error: No available copies of this book.\n";
        pressEnterToContinue();
        return;
    }
    
    // Check if student already has this book
    if(std::find(student->issuedBookIds.begin(), student->issuedBookIds.end(), bookId) != student->issuedBookIds.end()){
         std::cout << "Error: Student has already issued this book.\n";
        pressEnterToContinue();
        return;
    }


    book->issuedQuantity++;
    student->issuedBookIds.push_back(bookId);

    std::cout << "\nBook '" << book->title << "' issued to " << student->name << " successfully.\n";
    pressEnterToContinue();
}

void Library::returnBook() {
    clearScreen();
    std::cout << "--- Return Book ---\n";
    std::string studentId, bookId;

    std::cout << "Enter Student ID: ";
    std::cin >> studentId;
    Student* student = findStudentById(studentId);
    if (student == nullptr) {
        std::cout << "Error: Student not found.\n";
        pressEnterToContinue();
        return;
    }

    std::cout << "Enter Book ID: ";
    std::cin >> bookId;
    Book* book = findBookById(bookId);
    if (book == nullptr) {
        std::cout << "Error: Book not found.\n";
        pressEnterToContinue();
        return;
    }

    auto it = std::find(student->issuedBookIds.begin(), student->issuedBookIds.end(), bookId);

    if (it == student->issuedBookIds.end()) {
        std::cout << "Error: This book was not issued to this student.\n";
        pressEnterToContinue();
        return;
    }

    book->issuedQuantity--;
    student->issuedBookIds.erase(it);

    std::cout << "\nBook '" << book->title << "' returned successfully by " << student->name << ".\n";
    pressEnterToContinue();
}

void Library::saveData() {
    // Save books
    std::ofstream bookFile(books_file);
    if (bookFile.is_open()) {
        for (const auto& book : books) {
            bookFile << book.id << "," << book.title << "," << book.author
                     << "," << book.totalQuantity << "," << book.issuedQuantity << "\n";
        }
        bookFile.close();
    } else {
        std::cerr << "Error: Unable to save book data.\n";
    }

    // Save students
    std::ofstream studentFile(students_file);
    if (studentFile.is_open()) {
        for (const auto& student : students) {
            studentFile << student.id << "," << student.name;
            for (const auto& bookId : student.issuedBookIds) {
                studentFile << "," << bookId;
            }
            studentFile << "\n";
        }
        studentFile.close();
    } else {
        std::cerr << "Error: Unable to save student data.\n";
    }
}

void Library::loadData() {
    // Load books
    std::ifstream bookFile(books_file);
    std::string line;
    if (bookFile.is_open()) {
        while (std::getline(bookFile, line)) {
            std::stringstream ss(line);
            std::string id, title, author, totalQtyStr, issuedQtyStr;
            if (std::getline(ss, id, ',') && std::getline(ss, title, ',') &&
                std::getline(ss, author, ',') && std::getline(ss, totalQtyStr, ',') &&
                std::getline(ss, issuedQtyStr)) {
                
                Book book;
                book.id = id;
                book.title = title;
                book.author = author;
                book.totalQuantity = std::stoi(totalQtyStr);
                book.issuedQuantity = std::stoi(issuedQtyStr);
                books.push_back(book);
            }
        }
        bookFile.close();
    }

    // Load students
    std::ifstream studentFile(students_file);
    if (studentFile.is_open()) {
        while (std::getline(studentFile, line)) {
            std::stringstream ss(line);
            std::string id, name, bookId;
            if (std::getline(ss, id, ',') && std::getline(ss, name, ',')) {
                Student student(id, name);
                while (std::getline(ss, bookId, ',')) {
                    student.issuedBookIds.push_back(bookId);
                }
                students.push_back(student);
            }
        }
        studentFile.close();
    }
}

// --- Main Application Logic ---
void showMenu() {
    clearScreen();
    std::cout << "=====================================\n";
    std::cout << "   Library Management System\n";
    std::cout << "=====================================\n";
    std::cout << "1. Add New Book\n";
    std::cout << "2. Display All Books\n";
    std::cout << "3. Add New Student\n";
    std::cout << "4. Display All Students\n";
    std::cout << "5. Issue a Book\n";
    std::cout << "6. Return a Book\n";
    std::cout << "7. Exit\n";
    std::cout << "-------------------------------------\n";
    std::cout << "Enter your choice: ";
}


int main() {
    Library library;
    int choice;

    do {
        showMenu();
        std::cin >> choice;
        
        // Input validation
        if (std::cin.fail()) {
            std::cin.clear(); // clear input buffer to restore cin to a usable state
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // ignore last input
            choice = 0; // Set choice to a value that triggers the default case
        }


        switch (choice) {
            case 1:
                library.addBook();
                break;
            case 2:
                library.displayAllBooks();
                break;
            case 3:
                library.addStudent();
                break;
            case 4:
                library.displayAllStudents();
                break;
            case 5:
                library.issueBook();
                break;
            case 6:
                library.returnBook();
                break;
            case 7:
                std::cout << "Thank you for using the Library Management System. Saving data...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                pressEnterToContinue();
                break;
        }
    } while (choice != 7);

    return 0;
}

