#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

// Jehlyen Fuller | 10/14/2025
// ==============================
// Domain model for a Course row
// ==============================
struct Course {
    std::string number;              // e.g., CSCI200
    std::string title;               // e.g., Data Structures
    std::vector<std::string> prereq; // e.g., { "CSCI101", "MATH201" }
};

// -------------------------------
// Small string utilities 
// -------------------------------
static inline std::string trim(std::string s) {
    auto not_space = [](int ch) { return !std::isspace(ch); };
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), not_space));
    s.erase(std::find_if(s.rbegin(), s.rend(), not_space).base(), s.end());
    return s;
}

// canonicalize course codes for consistent keys
static inline std::string upper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return s;
}

// ===========================================
// Binary Search Tree to maintain alpha order
// ===========================================
struct BSTNode {
    Course course;
    std::unique_ptr<BSTNode> left;
    std::unique_ptr<BSTNode> right;
    explicit BSTNode(const Course& c) : course(c) {}
};

class CourseBST {
public:
    void insert(const Course& c) { insertImpl(root_, c); }

    // In-order traversal naturally prints alphanumeric from lowest to highest
    void inOrderPrint() const { inOrderImpl(root_.get()); }

    const Course* find(const std::string& number) const {
        return findImpl(root_.get(), number);
    }

    bool contains(const std::string& number) const { return find(number) != nullptr; }

private:
    std::unique_ptr<BSTNode> root_;

    static void insertImpl(std::unique_ptr<BSTNode>& node, const Course& c) {
        if (!node) { node = std::make_unique<BSTNode>(c); return; }
        if (c.number < node->course.number)      insertImpl(node->left, c);
        else if (c.number > node->course.number) insertImpl(node->right, c);
        else                                      node->course = c; // update duplicate
    }

    static void inOrderImpl(const BSTNode* node) {
        if (!node) return;
        inOrderImpl(node->left.get());
        std::cout << node->course.number << ", " << node->course.title << "\n";
        inOrderImpl(node->right.get());
    }

    static const Course* findImpl(const BSTNode* node, const std::string& key) {
        if (!node) return nullptr;
        if (key == node->course.number) return &node->course;
        if (key < node->course.number)  return findImpl(node->left.get(), key);
        return findImpl(node->right.get(), key);
    }
};

// ====================================================
// Repository: loading & printing using only iostreams
// ====================================================
class CourseRepository {
public:
    // Load a simple comma-separated file:
    //   courseNumber,name,prereq1,prereq2,...
    bool loadFromFile(const std::string& filename) {
        std::ifstream fin(filename);
        if (!fin) {
            std::cerr << "Error: Could not open file '" << filename << "'.\n";
            return false;
        }

        // reset prior data
        bst_ = CourseBST{};
        titleIndex_.clear();
        loaded_ = false;

        std::string line;
        size_t lineNo = 0;
        while (std::getline(fin, line)) {
            ++lineNo;
            line = trim(line);
            if (line.empty()) continue; // ignore blank lines

            Course c;
            if (!parseSimpleCSV(line, c)) { // no CSV library; just split on ','
                std::cerr << "Warning: Skipping malformed line " << lineNo << ".\n";
                continue;
            }

            // normalize keys and store
            c.number = upper(c.number);
            for (auto& p : c.prereq) p = upper(p);

            if (bst_.contains(c.number)) {
                std::cerr << "Warning: Duplicate course '" << c.number
                          << "' at line " << lineNo << " — updating existing.\n";
            }
            bst_.insert(c);
            titleIndex_[c.number] = c.title;  // keep a simple number->title map
        }

        loaded_ = true;
        return true;
    }

    bool isLoaded() const { return loaded_; }

    void printAllCourses() const {
        if (!loaded_) {
            std::cout << "Data structure is empty. Please load the data first.\n";
            return;
        }
        std::cout << "\nHere is a sample schedule:\n\n";
        bst_.inOrderPrint();
        std::cout << "\n";
    }

    void printSingleCourse(const std::string& rawInput) const {
        if (!loaded_) {
            std::cout << "Data structure is empty. Please load the data first.\n";
            return;
        }

        std::string key = upper(trim(rawInput));
        const Course* c = bst_.find(key);
        if (!c) {
            std::cout << "Course '" << key << "' was not found.\n";
            return;
        }

        std::cout << c->number << ", " << c->title << "\n";
        if (c->prereq.empty()) {
            std::cout << "Prerequisites: None\n\n";
            return;
        }

        std::cout << "Prerequisites: ";
        for (size_t i = 0; i < c->prereq.size(); ++i) {
            std::cout << c->prereq[i];
            if (i + 1 < c->prereq.size()) std::cout << ", ";
        }
        std::cout << "\n\n";
    }

private:
    CourseBST bst_;
    std::unordered_map<std::string, std::string> titleIndex_;
    bool loaded_ = false;

    // Minimal CSV splitting: tokens separated by ','; no quotes/escapes in project data.
    static bool parseSimpleCSV(const std::string& line, Course& out) {
        std::vector<std::string> tokens;
        std::string token;
        std::stringstream ss(line);
        while (std::getline(ss, token, ',')) tokens.push_back(trim(token));
        if (tokens.size() < 2) return false; // must have courseNumber and title

        out.number = tokens[0];
        out.title  = tokens[1];
        out.prereq.clear();
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty()) out.prereq.push_back(tokens[i]);
        }
        return true;
    }
};

// =========================
// Menu / simple controller
// =========================
static void printMenu() {
    std::cout
        << "1. Load Data Structure.\n"
        << "2. Print Course List.\n"
        << "3. Print Course.\n"
        << "9. Exit\n\n";
}

static int getMenuChoice() {
    std::cout << "What would you like to do? ";
    std::string line;
    if (!std::getline(std::cin, line)) return 9; // EOF -> exit
    line = trim(line);
    // numeric check
    if (line.empty() || line.find_first_not_of("0123456789") != std::string::npos) {
        std::cout << "\n" << (line.empty() ? "Empty" : line) << " is not a valid option.\n\n";
        return -1;
    }
    int choice = std::stoi(line);
    if (choice != 1 && choice != 2 && choice != 3 && choice != 9) {
        std::cout << "\n" << choice << " is not a valid option.\n\n";
        return -1;
    }
    return choice;
}

int main() {
    std::cout << "Welcome to the course planner.\n\n";

    CourseRepository repo;
    bool running = true;

    while (running) {
        printMenu();
        int choice = getMenuChoice();
        if (choice == -1) continue;

        switch (choice) {
            case 1: {
                std::cout << "Enter the file name to load (e.g., courses.txt): ";
                std::string filename;
                std::getline(std::cin, filename);
                filename = trim(filename);
                if (filename.empty()) {
                    std::cout << "Error: filename cannot be empty.\n\n";
                    break;
                }
                bool ok = repo.loadFromFile(filename);
                if (ok) std::cout << "Data loaded successfully.\n\n";
                else    std::cout << "Data load failed. Please check the file and try again.\n\n";
                break;
            }
            case 2:
                repo.printAllCourses();
                break;
            case 3: {
                std::cout << "Please enter a course number to get information: ";
                std::string course;
                std::getline(std::cin, course);
                repo.printSingleCourse(course);
                break;
            }
            case 9:
                running = false;
                std::cout << "Thank you for using the course planner!\n";
                break;
        }
    }
    return 0;
}
