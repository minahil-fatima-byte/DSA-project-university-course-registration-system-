#include <iostream>
#include <string>
#include <limits>
using namespace std;
/*
    UNIVERSITY COURSE REGISTRATION SYSTEM - PHASE 1
    Phase 1 includes:
    1. Structures
    2. Dynamic arrays and pointers
    3. Linear Search and Binary Search
    4. Bubble Sort and Insertion Sort
    5. Binary Search Tree (BST) for course IDs
    Phase 2 will extend this project with:
    Stack (Undo), Queue (Waitlist), Registrations,
    Prerequisite Graph, DFS and Cycle Detection.
*/
struct Student
{
    int id;
    string name;
    string department;
};
struct Course
{
    int id;
    string title;
    int creditHours;
    int capacity;
};
struct TreeNode
{
    int courseId;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int id)
    {
        courseId = id;
        left = nullptr;
        right = nullptr;
    }
};
Student* students = nullptr;
Course* courses = nullptr;
int studentCount = 0, studentCapacity = 2;
int courseCount = 0, courseCapacity = 2;
TreeNode* courseRoot = nullptr;
int readInt(const string& prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
string readText(const string& prompt)
{
    string value;
    while (true)
    {
        cout << prompt;
        getline(cin, value);
        if (!value.empty()) return value;
        cout << "This field cannot be empty.\n";
    }
}
template <typename T>
void resizeArray(T*& array, int& capacity, int count)
{
    int newCapacity = capacity * 2;
    T* newArray = new T[newCapacity];
    for (int i = 0; i < count; i++) newArray[i] = array[i];
    delete[] array;
    array = newArray;
    capacity = newCapacity;
}
int findStudentLinear(int id)
{
    for (int i = 0; i < studentCount; i++)
        if (students[i].id == id) return i;
    return -1;
}
int findCourseLinear(int id)
{
    for (int i = 0; i < courseCount; i++)
        if (courses[i].id == id) return i;
    return -1;
}
int binarySearchStudent(int id)
{
    int low = 0, high = studentCount - 1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (students[mid].id == id) return mid;
        if (students[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}
void bubbleSortStudents()
{
    for (int i = 0; i < studentCount - 1; i++)
        for (int j = 0; j < studentCount - i - 1; j++)
            if (students[j].id > students[j + 1].id)
            {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
    cout << "Students sorted by ID using Bubble Sort.\n";
}
void insertionSortCourses()
{
    for (int i = 1; i < courseCount; i++)
    {
        Course key = courses[i];
        int j = i - 1;
        while (j >= 0 && courses[j].id > key.id)
        {
            courses[j + 1] = courses[j];
            j--;
        }
        courses[j + 1] = key;
    }
    cout << "Courses sorted by ID using Insertion Sort.\n";
}
TreeNode* insertTree(TreeNode* root, int id)
{
    if (root == nullptr) return new TreeNode(id);
    if (id < root->courseId) root->left = insertTree(root->left, id);
    else if (id > root->courseId) root->right = insertTree(root->right, id);
    return root;
}
bool searchTree(TreeNode* root, int id)
{
    if (root == nullptr) return false;
    if (root->courseId == id) return true;
    if (id < root->courseId) return searchTree(root->left, id);
    return searchTree(root->right, id);
}
TreeNode* smallestNode(TreeNode* root)
{
    while (root != nullptr && root->left != nullptr) root = root->left;
    return root;
}
TreeNode* deleteTreeNode(TreeNode* root, int id)
{
    if (root == nullptr) return nullptr;
    if (id < root->courseId) root->left = deleteTreeNode(root->left, id);
    else if (id > root->courseId) root->right = deleteTreeNode(root->right, id);
    else
    {
        if (root->left == nullptr)
        {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == nullptr)
        {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }
        TreeNode* temp = smallestNode(root->right);
        root->courseId = temp->courseId;
        root->right = deleteTreeNode(root->right, temp->courseId);
    }
    return root;
}
void displayTreeInOrder(TreeNode* root)
{
    if (root == nullptr) return;
    displayTreeInOrder(root->left);
    cout << root->courseId << " ";
    displayTreeInOrder(root->right);
}
void deleteTree(TreeNode* root)
{
    if (root == nullptr) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}
void addStudent()
{
    int id = readInt("Enter student ID: ");
    if (id <= 0) { cout << "Student ID must be positive.\n"; return; }
    if (findStudentLinear(id) != -1) { cout << "Student ID already exists.\n"; return; }
    if (studentCount == studentCapacity) resizeArray(students, studentCapacity, studentCount);
    students[studentCount].id = id;
    students[studentCount].name = readText("Enter student name: ");
    students[studentCount].department = readText("Enter department: ");
    studentCount++;
    cout << "Student added successfully.\n";
}
void displayStudents()
{
    if (studentCount == 0) { cout << "No students found.\n"; return; }
    for (int i = 0; i < studentCount; i++)
        cout << "ID: " << students[i].id << " | Name: " << students[i].name
             << " | Department: " << students[i].department << '\n';
}
void searchStudentLinearMenu()
{
    int id = readInt("Enter student ID: ");
    int index = findStudentLinear(id);
    if (index == -1) cout << "Student not found.\n";
    else cout << "Found: " << students[index].name << " | " << students[index].department << '\n';
}
void searchStudentBinaryMenu()
{
    bubbleSortStudents();
    int id = readInt("Enter student ID for Binary Search: ");
    int index = binarySearchStudent(id);
    if (index == -1) cout << "Student not found.\n";
    else cout << "Binary Search found: " << students[index].name << '\n';
}
void updateStudent()
{
    int id = readInt("Enter student ID to update: ");
    int index = findStudentLinear(id);
    if (index == -1) { cout << "Student not found.\n"; return; }
    students[index].name = readText("Enter new name: ");
    students[index].department = readText("Enter new department: ");
    cout << "Student updated.\n";
}
void deleteStudent()
{
    int id = readInt("Enter student ID to delete: ");
    int index = findStudentLinear(id);
    if (index == -1) { cout << "Student not found.\n"; return; }
    for (int i = index; i < studentCount - 1; i++) students[i] = students[i + 1];
    studentCount--;
    cout << "Student deleted.\n";
}
void addCourse()
{
    int id = readInt("Enter course ID: ");
    if (id <= 0) { cout << "Course ID must be positive.\n"; return; }
    if (searchTree(courseRoot, id)) { cout << "Course ID already exists.\n"; return; }
    string title = readText("Enter course title: ");
    int hours = readInt("Enter credit hours: ");
    int seats = readInt("Enter maximum seats: ");
    if (hours <= 0 || seats <= 0) { cout << "Credit hours and seats must be positive.\n"; return; }
    if (courseCount == courseCapacity) resizeArray(courses, courseCapacity, courseCount);
    courses[courseCount].id = id;
    courses[courseCount].title = title;
    courses[courseCount].creditHours = hours;
    courses[courseCount].capacity = seats;
    courseCount++;
    courseRoot = insertTree(courseRoot, id);
    cout << "Course added successfully.\n";
}
void displayCourses()
{
    if (courseCount == 0) { cout << "No courses found.\n"; return; }
    for (int i = 0; i < courseCount; i++)
        cout << "ID: " << courses[i].id << " | Title: " << courses[i].title
             << " | Credit Hours: " << courses[i].creditHours
             << " | Capacity: " << courses[i].capacity << '\n';
}
void searchCourseBST()
{
    int id = readInt("Enter course ID to search: ");
    if (!searchTree(courseRoot, id)) { cout << "Course not found in BST.\n"; return; }
    int index = findCourseLinear(id);
    if (index != -1) cout << "BST found course: " << courses[index].title << '\n';
}
void updateCourse()
{
    int id = readInt("Enter course ID to update: ");
    int index = findCourseLinear(id);
    if (index == -1) { cout << "Course not found.\n"; return; }
    string title = readText("Enter new course title: ");
    int hours = readInt("Enter new credit hours: ");
    int seats = readInt("Enter new capacity: ");
    if (hours <= 0 || seats <= 0) { cout << "Values must be positive.\n"; return; }
    courses[index].title = title;
    courses[index].creditHours = hours;
    courses[index].capacity = seats;
    cout << "Course updated.\n";
}
void deleteCourse()
{
    int id = readInt("Enter course ID to delete: ");
    int index = findCourseLinear(id);
    if (index == -1) { cout << "Course not found.\n"; return; }
    courseRoot = deleteTreeNode(courseRoot, id);
    for (int i = index; i < courseCount - 1; i++) courses[i] = courses[i + 1];
    courseCount--;
    cout << "Course deleted.\n";
}
void showMenu()
{
    cout << "\n===== UNIVERSITY COURSE REGISTRATION SYSTEM - PHASE 1 =====\n"
         << "STUDENTS\n1. Add Student\n2. Display Students\n3. Linear Search Student\n"
         << "4. Update Student\n5. Delete Student\n6. Bubble Sort Students\n"
         << "7. Binary Search Student\nCOURSES\n8. Add Course\n9. Display Courses\n"
         << "10. Update Course\n11. Search Course using BST\n12. Display Course BST\n"
         << "13. Insertion Sort Courses\n14. Delete Course\n0. Exit\n";
}
int main()
{
    students = new Student[studentCapacity];
    courses = new Course[courseCapacity];
    int choice;
    do
    {
        showMenu();
        choice = readInt("Enter your choice: ");
        switch (choice)
        {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudentLinearMenu(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: bubbleSortStudents(); break;
            case 7: searchStudentBinaryMenu(); break;
            case 8: addCourse(); break;
            case 9: displayCourses(); break;
            case 10: updateCourse(); break;
            case 11: searchCourseBST(); break;
            case 12:
                if (courseRoot == nullptr) cout << "Course BST is empty.\n";
                else { cout << "Course IDs in sorted order: "; displayTreeInOrder(courseRoot); cout << '\n'; }
                break;
            case 13: insertionSortCourses(); break;
            case 14: deleteCourse(); break;
            case 0: cout << "Phase 1 completed. Thank you.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    delete[] students;
    delete[] courses;
    deleteTree(courseRoot);
    return 0;
}
