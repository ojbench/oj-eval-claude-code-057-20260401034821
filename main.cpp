#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;

struct Student {
    string id;        // 9-digit student ID
    string name;      // Name (1-19 chars)
    int score;        // Score (0-100)
    int order;        // Order of addition (for stable sort by score)

    Student(string id, string name, int score, int order)
        : id(id), name(name), score(score), order(order) {}
};

class StudentManager {
private:
    vector<Student> students;
    unordered_map<string, int> idToIndex;    // Map student ID to index in students vector
    unordered_map<string, int> nameToIndex;  // Map name to index in students vector

public:
    // Command 1: Add student
    void addStudent(const string& id, const string& name, int score) {
        if (idToIndex.find(id) != idToIndex.end()) {
            cout << "FAILED" << endl;
            return;
        }

        int index = students.size();
        students.emplace_back(id, name, score, index);
        idToIndex[id] = index;
        nameToIndex[name] = index;
        cout << "SUCCESS" << endl;
    }

    // Command 2: Display all students (in order added)
    void displayAll() {
        for (const auto& student : students) {
            cout << student.id << " " << student.name << " " << student.score << endl;
        }
    }

    // Command 3: Query by student ID
    void queryById(const string& id) {
        int index = idToIndex[id];
        const Student& s = students[index];
        cout << s.id << " " << s.name << " " << s.score << endl;
    }

    // Command 4: Query by name
    void queryByName(const string& name) {
        int index = nameToIndex[name];
        const Student& s = students[index];
        cout << s.id << " " << s.name << " " << s.score << endl;
    }

    // Command 5: Sort by ID (ascending) and display
    void sortById() {
        vector<Student> sorted = students;
        sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) {
            return a.id < b.id;
        });

        for (const auto& student : sorted) {
            cout << student.id << " " << student.name << " " << student.score << endl;
        }
    }

    // Command 6: Sort by score (descending, stable by order) and display
    void sortByScore() {
        vector<Student> sorted = students;
        // Stable sort to maintain order for same scores
        stable_sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) {
            return a.score > b.score;
        });

        for (const auto& student : sorted) {
            cout << student.id << " " << student.name << " " << student.score << endl;
        }
    }
};

int main() {
    StudentManager manager;
    int command;

    while (cin >> command) {
        if (command == 1) {
            // Add student
            string id, name;
            int score;
            cin >> id >> name >> score;
            manager.addStudent(id, name, score);
        } else if (command == 2) {
            // Display all
            manager.displayAll();
        } else if (command == 3) {
            // Query by ID
            string id;
            cin >> id;
            manager.queryById(id);
        } else if (command == 4) {
            // Query by name
            string name;
            cin >> name;
            manager.queryByName(name);
        } else if (command == 5) {
            // Sort by ID
            manager.sortById();
        } else if (command == 6) {
            // Sort by score
            manager.sortByScore();
        } else if (command == 7) {
            // Exit
            cout << "END" << endl;
            break;
        }
    }

    return 0;
}
