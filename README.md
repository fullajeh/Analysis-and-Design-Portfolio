# Course Planner – Binary Search Tree Project  
**Author:** Jehlyen Fuller  

---

## Project Overview
This project implements a **Course Planner** system in C++ that stores and organizes university course information using a **Binary Search Tree (BST)** data structure. The application loads course data from a text file, sorts it automatically in **alphanumeric order**, and allows users to print a full course list or view individual course details (including prerequisites).  

The focus was on designing an efficient, readable, and extensible software system that demonstrates how **data structures directly influence software performance and maintainability**.

---

## What Problem Was I Solving?
The core problem was building a program that could **read, store, sort, and retrieve** course information for a Computer Science curriculum efficiently.  
Instead of relying on basic arrays or vectors, I needed a structure that could naturally maintain **sorted order** without requiring a full re-sort each time new data was added. The BST provided an elegant solution: insertions automatically preserved order, enabling fast searches and ordered printing in O(log n) time.

This reflects a real-world software design challenge--- selecting the right data structure to balance **efficiency, scalability, and simplicity**.

---

## How I Approached the Problem
My approach was to first focus on **data modeling**: I created a `Course` struct to encapsulate the course number, title, and prerequisites.  
From there, I implemented a **custom Binary Search Tree** with smart pointers (`std::unique_ptr`) for safe, memory-leak-free ownership. The `CourseBST` class handled insertions, in-order traversal for sorted output, and efficient lookups.

By structuring the project this way, I separated concerns between the **data model**, **repository logic**, and **user interface**, mirroring modern software engineering principles like modularity and encapsulation.

---

## Overcoming Roadblocks
One challenge was ensuring **input validation and error handling** when reading from files.  
Malformed CSV lines or duplicate course codes could easily crash the program or cause incorrect BST behavior.  
To overcome this, I built a custom CSV parser using `std::stringstream` and added logic to handle duplicates gracefully by updating existing nodes instead of breaking the tree.

Another obstacle was maintaining **clean console interaction**. I designed a simple menu loop with robust input checking to prevent invalid entries--- mimicking the defensive programming mindset used in production systems.

---

## How This Project Expanded My Software Design Approach
Working on this project reinforced the importance of **choosing the right data structure early in design**.  
It showed how a seemingly simple requirement, such as printing sorted course lists, can dramatically affect code complexity depending on the structure chosen.  

It also deepened my appreciation for **object-oriented design**, emphasizing the role of reusable components (`Course`, `CourseBST`, `CourseRepository`) and single-responsibility principles.  
The result was a system that could easily be extended--- for instance, adding file export features or replacing the BST with a hash map--- without rewriting core logic.

---

## How My Programming Style Evolved
This project evolved the way I think about **maintainability, readability, and adaptability**.  
I began using clear naming conventions, inline helper functions like `trim()` and `upper()`, and comments that explain *why* code exists—not just *what* it does.  

Using modern C++ features such as `unique_ptr` and range-based loops improved both safety and readability.  
The final program is not just functional--- it’s **modular, self-documenting, and scalable**, reflecting habits that translate directly into professional software development.

---

## Key Takeaways
- **Data structures** are foundational--- picking the right one simplifies everything that follows.  
- **Encapsulation and modularity** make software easier to test and extend.  
- **Readable, well-structured code** is just as valuable as efficient algorithms.  
- Designing with **future adaptability in mind** prepares software for real-world growth.

