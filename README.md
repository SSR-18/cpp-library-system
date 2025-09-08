# **C++ Library Management System**

A simple, console-based Library Management System built with C++. This project demonstrates object-oriented programming principles, file handling for data persistence, and a clean, menu-driven user interface.

## **Features**

* **Object-Oriented Design:** Uses Book, Student, and Library classes to create a well-structured and maintainable codebase.  
* **Book Management:**  
  * Add new books with ID, title, author, and quantity.  
  * View a list of all books in the library, including available copies.  
* **Student Management:**  
  * Register new students with an ID and name.  
  * View a list of all registered students.  
* **Core Library Operations:**  
  * Issue books to registered students.  
  * Return books, making them available again.  
  * Prevents issuing unavailable books or books already issued to the same student.  
* **Data Persistence:**  
  * All book and student data is automatically saved to books.txt and students.txt.  
  * Data is loaded automatically when the application starts, so your records are never lost.

## **How to Compile and Run**

This project can be compiled with any standard C++ compiler (like g++).

### **Prerequisites**

* A C++ compiler (like g++ or Clang).

### **Compilation Steps**

1. Save the library\_management.cpp file to a directory on your computer.  
2. Open a terminal or command prompt and navigate to that directory.  
3. Run the following command to compile the program:  
   g++ library\_management.cpp \-o library\_app \-std=c++11

### **Running the Application**

Once compiled, you can run the application with this command:

./library\_app

You will be greeted with a menu to begin managing the library.