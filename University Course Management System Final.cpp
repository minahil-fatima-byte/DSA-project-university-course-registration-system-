#include <iostream>
#include <string>
using namespace std;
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
    int enrolled;
};
struct Registration
{
    int studentId;
    int courseId;
};
struct Prerequisite
{
    int prerequisiteId;
    int courseId;
};
struct Action
{
    int studentId;
    int courseId;
    bool wasRegistration;
    int promotedStudentId;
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
struct QueueNode
{
    int studentId;
    int courseId;
    QueueNode* next;
    QueueNode(int student, int course)
    {
        studentId = student;
        courseId = course;
        next = nullptr;
    }
};
Student* students = nullptr;
Course* courses = nullptr;
Registration* registrations = nullptr;
Prerequisite* prerequisites = nullptr;
int studentCount = 0;
int studentCapacity = 2;
int courseCount = 0;
int courseCapacity = 2;
int registrationCount = 0;
int registrationCapacity = 2;
int prerequisiteCount = 0;
int prerequisiteCapacity = 2;
TreeNode* courseRoot = nullptr;
const int MAX_STACK = 500;
Action actionStack[MAX_STACK];
int stackTop = -1;
QueueNode* waitFront = nullptr;
QueueNode* waitRear = nullptr;
int readInt(string prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(10000, '\n');
            return value;
        }
        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}
string readText(string prompt)
{
    string value;
    while (true)
    {
        cout << prompt;
        getline(cin, value);
        if (value != "")
        {
            return value;
        }
        cout << "This field cannot be empty.\n";
    }
}
void resizeStudents()
{
    int newCapacity = studentCapacity * 2;
    Student* newArray = new Student[newCapacity];
    for (int i = 0; i < studentCount; i++)
    {
        newArray[i] = students[i];
    }
    delete[] students;
    students = newArray;
    studentCapacity = newCapacity;
}
void resizeCourses()
{
    int newCapacity = courseCapacity * 2;
    Course* newArray = new Course[newCapacity];
    for (int i = 0; i < courseCount; i++)
    {
        newArray[i] = courses[i];
    }
    delete[] courses;
    courses = newArray;
    courseCapacity = newCapacity;
}
void resizeRegistrations()
{
    int newCapacity = registrationCapacity * 2;
    Registration* newArray = new Registration[newCapacity];
    for (int i = 0; i < registrationCount; i++)
    {
        newArray[i] = registrations[i];
    }
    delete[] registrations;
    registrations = newArray;
    registrationCapacity = newCapacity;
}
void resizePrerequisites()
{
    int newCapacity = prerequisiteCapacity * 2;
    Prerequisite* newArray = new Prerequisite[newCapacity];
    for (int i = 0; i < prerequisiteCount; i++)
    {
        newArray[i] = prerequisites[i];
    }
    delete[] prerequisites;
    prerequisites = newArray;
    prerequisiteCapacity = newCapacity;
}
int findStudentLinear(int id)
{
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].id == id)
        {
            return i;
        }
    }
    return -1;
}
int findCourseLinear(int id)
{
    for (int i = 0; i < courseCount; i++)
    {
        if (courses[i].id == id)
        {
            return i;
        }
    }
    return -1;
}
int findRegistration(int studentId, int courseId)
{
    for (int i = 0; i < registrationCount; i++)
    {
        if (registrations[i].studentId == studentId &&
            registrations[i].courseId == courseId)
        {
            return i;
        }
    }
    return -1;
}
int binarySearchStudent(int id)
{
    int low = 0;
    int high = studentCount - 1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (students[mid].id == id)
        {
            return mid;
        }
        if (students[mid].id < id)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return -1;
}
bool isStackEmpty()
{
    return stackTop == -1;
}
bool pushAction(Action action)
{
    if (stackTop == MAX_STACK - 1)
    {
        cout << "Undo history is full. This action cannot be undone.\n";
        return false;
    }
    stackTop++;
    actionStack[stackTop] = action;
    return true;
}
Action popAction()
{
    Action action = actionStack[stackTop];
    stackTop--;
    return action;
}
void removeActionsForStudent(int studentId)
{
    int newTop = -1;
    for (int i = 0; i <= stackTop; i++)
    {
        if (actionStack[i].studentId != studentId &&
            actionStack[i].promotedStudentId != studentId)
        {
            actionStack[++newTop] = actionStack[i];
        }
    }
    stackTop = newTop;
}
void removeActionsForCourse(int courseId)
{
    int newTop = -1;
    for (int i = 0; i <= stackTop; i++)
    {
        if (actionStack[i].courseId != courseId)
        {
            actionStack[++newTop] = actionStack[i];
        }
    }
    stackTop = newTop;
}
bool isQueueEmpty()
{
    return waitFront == nullptr;
}
bool isAlreadyWaiting(int studentId, int courseId)
{
    QueueNode* current = waitFront;
    while (current != nullptr)
    {
        if (current->studentId == studentId &&
            current->courseId == courseId)
        {
            return true;
        }
        current = current->next;
    }
    return false;
}
void enqueueWaitlist(int studentId, int courseId)
{
    QueueNode* newNode = new QueueNode(studentId, courseId);
    if (isQueueEmpty())
    {
        waitFront = newNode;
        waitRear = newNode;
    }
    else
    {
        waitRear->next = newNode;
        waitRear = newNode;
    }
}
void enqueueFront(int studentId, int courseId)
{
    QueueNode* newNode = new QueueNode(studentId, courseId);
    newNode->next = waitFront;
    waitFront = newNode;
    if (waitRear == nullptr)
    {
        waitRear = newNode;
    }
}
void removeWaitlistEntry(int studentId, int courseId)
{
    QueueNode* current = waitFront;
    QueueNode* previous = nullptr;
    while (current != nullptr)
    {
        if (current->studentId == studentId &&
            current->courseId == courseId)
        {
            if (previous == nullptr)
            {
                waitFront = current->next;
            }
            else
            {
                previous->next = current->next;
            }
            if (waitRear == current)
            {
                waitRear = previous;
            }
            delete current;
            return;
        }
        previous = current;
        current = current->next;
    }
}
void removeStudentFromWaitlist(int studentId)
{
    QueueNode* current = waitFront;
    QueueNode* previous = nullptr;
    while (current != nullptr)
    {
        if (current->studentId == studentId)
        {
            QueueNode* temp = current;
            if (previous == nullptr)
            {
                waitFront = current->next;
            }
            else
            {
                previous->next = current->next;
            }
            current = current->next;
            if (waitRear == temp)
            {
                waitRear = previous;
            }
            delete temp;
        }
        else
        {
            previous = current;
            current = current->next;
        }
    }
}
void displayWaitlist()
{
    if (isQueueEmpty())
    {
        cout << "Waitlist is empty.\n";
        return;
    }
    cout << "\n---------- COURSE WAITLIST ----------\n";
    QueueNode* current = waitFront;
    while (current != nullptr)
    {
        cout << "Student ID: " << current->studentId
             << " | Course ID: " << current->courseId << '\n';
        current = current->next;
    }
}
void freeWaitlist()
{
    while (!isQueueEmpty())
    {
        QueueNode* temp = waitFront;
        waitFront = waitFront->next;
        delete temp;
    }
    waitRear = nullptr;
}
TreeNode* insertTree(TreeNode* root, int id)
{
    if (root == nullptr)
    {
        return new TreeNode(id);
    }
    if (id < root->courseId)
    {
        root->left = insertTree(root->left, id);
    }
    else if (id > root->courseId)
    {
        root->right = insertTree(root->right, id);
    }
    return root;
}
bool searchTree(TreeNode* root, int id)
{
    if (root == nullptr)
    {
        return false;
    }
    if (root->courseId == id)
    {
        return true;
    }
    if (id < root->courseId)
    {
        return searchTree(root->left, id);
    }
    return searchTree(root->right, id);
}
TreeNode* findSmallest(TreeNode* root)
{
    while (root != nullptr && root->left != nullptr)
    {
        root = root->left;
    }
    return root;
}
TreeNode* deleteTreeNode(TreeNode* root, int id)
{
    if (root == nullptr)
    {
        return nullptr;
    }
    if (id < root->courseId)
    {
        root->left = deleteTreeNode(root->left, id);
    }
    else if (id > root->courseId)
    {
        root->right = deleteTreeNode(root->right, id);
    }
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
        TreeNode* temp = findSmallest(root->right);
        root->courseId = temp->courseId;
        root->right = deleteTreeNode(root->right, temp->courseId);
    }
    return root;
}
void displayTreeInOrder(TreeNode* root)
{
    if (root == nullptr)
    {
        return;
    }
    displayTreeInOrder(root->left);
    cout << root->courseId << " ";
    displayTreeInOrder(root->right);
}
void deleteTree(TreeNode* root)
{
    if (root == nullptr)
    {
        return;
    }
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}
void bubbleSortStudents()
{
    for (int i = 0; i < studentCount - 1; i++)
    {
        for (int j = 0; j < studentCount - i - 1; j++)
        {
            if (students[j].id > students[j + 1].id)
            {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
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
void addStudent()
{
    int id = readInt("Enter student ID: ");
    if (id <= 0)
    {
        cout << "Student ID must be positive.\n";
        return;
    }
    if (findStudentLinear(id) != -1)
    {
        cout << "Student ID already exists.\n";
        return;
    }
    if (studentCount == studentCapacity)
    {
        resizeStudents();
    }
    students[studentCount].id = id;
    students[studentCount].name = readText("Enter student name: ");
    students[studentCount].department = readText("Enter department: ");
    studentCount++;
    cout << "Student added successfully.\n";
}
void displayStudents()
{
    if (studentCount == 0)
    {
        cout << "No students found.\n";
        return;
    }
    cout << "\n---------- STUDENT RECORDS ----------\n";
    for (int i = 0; i < studentCount; i++)
    {
        cout << "ID: " << students[i].id
             << "\nName: " << students[i].name
             << "\nDepartment: " << students[i].department
             << "\n-------------------------------------\n";
    }
}
void searchStudent()
{
    int id = readInt("Enter student ID to search: ");
    int index = findStudentLinear(id);
    if (index == -1)
    {
        cout << "Student not found.\n";
    }
    else
    {
        cout << "Student found: " << students[index].name
             << " | Department: " << students[index].department << '\n';
    }
}
void binarySearchStudentMenu()
{
    bubbleSortStudents();
    int id = readInt("Enter student ID for binary search: ");
    int index = binarySearchStudent(id);
    if (index == -1)
    {
        cout << "Student not found.\n";
    }
    else
    {
        cout << "Binary search found: " << students[index].name << '\n';
    }
}
void updateStudent()
{
    int id = readInt("Enter student ID to update: ");
    int index = findStudentLinear(id);
    if (index == -1)
    {
        cout << "Student not found.\n";
        return;
    }
    students[index].name = readText("Enter new name: ");
    students[index].department = readText("Enter new department: ");
    cout << "Student updated successfully.\n";
}
bool removeRegistrationRecord(int studentId, int courseId);
int promoteWaitlistedStudent(int courseId);
void deleteStudent()
{
    int id = readInt("Enter student ID to delete: ");
    int index = findStudentLinear(id);
    if (index == -1)
    {
        cout << "Student not found.\n";
        return;
    }
    removeActionsForStudent(id);
    removeStudentFromWaitlist(id);
    for (int i = 0; i < registrationCount; )
    {
        if (registrations[i].studentId == id)
        {
            int courseId = registrations[i].courseId;
            removeRegistrationRecord(id, courseId);
            promoteWaitlistedStudent(courseId);
        }
        else
        {
            i++;
        }
    }
    for (int i = index; i < studentCount - 1; i++)
    {
        students[i] = students[i + 1];
    }
    studentCount--;
    cout << "Student and related records deleted.\n";
}
void addCourse()
{
    int id = readInt("Enter course ID: ");
    if (id <= 0)
    {
        cout << "Course ID must be positive.\n";
        return;
    }
    if (searchTree(courseRoot, id))
    {
        cout << "Course ID already exists.\n";
        return;
    }
    string title = readText("Enter course title: ");
    int hours = readInt("Enter credit hours: ");
    int seats = readInt("Enter maximum seats: ");
    if (hours <= 0 || seats <= 0)
    {
        cout << "Credit hours and seats must be positive.\n";
        return;
    }
    if (courseCount == courseCapacity)
    {
        resizeCourses();
    }
    courses[courseCount].id = id;
    courses[courseCount].title = title;
    courses[courseCount].creditHours = hours;
    courses[courseCount].capacity = seats;
    courses[courseCount].enrolled = 0;
    courseCount++;
    courseRoot = insertTree(courseRoot, id);
    cout << "Course added successfully.\n";
}
void displayCourses()
{
    if (courseCount == 0)
    {
        cout << "No courses found.\n";
        return;
    }
    cout << "\n---------- COURSE RECORDS ----------\n";
    for (int i = 0; i < courseCount; i++)
    {
        cout << "Course ID: " << courses[i].id
             << "\nTitle: " << courses[i].title
             << "\nCredit Hours: " << courses[i].creditHours
             << "\nSeats: " << courses[i].enrolled
             << "/" << courses[i].capacity
             << "\n------------------------------------\n";
    }
}
void searchCourseUsingTree()
{
    int id = readInt("Enter course ID to search: ");
    if (!searchTree(courseRoot, id))
    {
        cout << "Course not found in Binary Search Tree.\n";
        return;
    }
    int index = findCourseLinear(id);
    if (index != -1)
    {
        cout << "Course found: " << courses[index].title << '\n';
    }
}
void updateCourse()
{
    int id = readInt("Enter course ID to update: ");
    int index = findCourseLinear(id);
    if (index == -1)
    {
        cout << "Course not found.\n";
        return;
    }
    string title = readText("Enter new course title: ");
    int hours = readInt("Enter new credit hours: ");
    int seats = readInt("Enter new maximum seats: ");
    if (hours <= 0 || seats <= 0 || seats < courses[index].enrolled)
    {
        cout << "Invalid values. Capacity must be positive and cannot be below enrollment.\n";
        return;
    }
    courses[index].title = title;
    courses[index].creditHours = hours;
    courses[index].capacity = seats;
    cout << "Course updated successfully.\n";
}
void displayCourseTree()
{
    if (courseRoot == nullptr)
    {
        cout << "Course tree is empty.\n";
        return;
    }
    cout << "Course IDs in BST (in-order): ";
    displayTreeInOrder(courseRoot);
    cout << '\n';
}
void addPrerequisite()
{
    int prerequisiteId = readInt("Enter prerequisite course ID: ");
    int courseId = readInt("Enter course ID that requires it: ");
    if (findCourseLinear(prerequisiteId) == -1 ||
        findCourseLinear(courseId) == -1)
    {
        cout << "Both courses must exist first.\n";
        return;
    }
    if (prerequisiteId == courseId)
    {
        cout << "A course cannot be its own prerequisite.\n";
        return;
    }
    for (int i = 0; i < prerequisiteCount; i++)
    {
        if (prerequisites[i].prerequisiteId == prerequisiteId &&
            prerequisites[i].courseId == courseId)
        {
            cout << "This prerequisite already exists.\n";
            return;
        }
    }
    if (prerequisiteCount == prerequisiteCapacity)
    {
        resizePrerequisites();
    }
    prerequisites[prerequisiteCount].prerequisiteId = prerequisiteId;
    prerequisites[prerequisiteCount].courseId = courseId;
    prerequisiteCount++;
    cout << "Prerequisite relationship added.\n";
}
void displayGraph()
{
    if (courseCount == 0)
    {
        cout << "No courses available.\n";
        return;
    }
    cout << "\n---------- COURSE PREREQUISITE GRAPH ----------\n";
    cout << "An arrow A -> B means A is a prerequisite for B.\n";
    if (prerequisiteCount == 0)
    {
        cout << "No prerequisite relationships added yet.\n";
        return;
    }
    for (int i = 0; i < prerequisiteCount; i++)
    {
        int from = findCourseLinear(prerequisites[i].prerequisiteId);
        int to = findCourseLinear(prerequisites[i].courseId);
        if (from != -1 && to != -1)
        {
            cout << courses[from].title << " -> "
                 << courses[to].title << '\n';
        }
    }
}
void addRegistrationRecord(int studentId, int courseId)
{
    if (registrationCount == registrationCapacity)
    {
        resizeRegistrations();
    }
    registrations[registrationCount].studentId = studentId;
    registrations[registrationCount].courseId = courseId;
    registrationCount++;
    int index = findCourseLinear(courseId);
    if (index != -1)
    {
        courses[index].enrolled++;
    }
}
bool removeRegistrationRecord(int studentId, int courseId)
{
    int index = findRegistration(studentId, courseId);
    if (index == -1)
    {
        return false;
    }
    for (int i = index; i < registrationCount - 1; i++)
    {
        registrations[i] = registrations[i + 1];
    }
    registrationCount--;
    int courseIndex = findCourseLinear(courseId);
    if (courseIndex != -1 && courses[courseIndex].enrolled > 0)
    {
        courses[courseIndex].enrolled--;
    }
    return true;
}
bool hasAllPrerequisites(int studentId, int courseId)
{
    for (int i = 0; i < prerequisiteCount; i++)
    {
        if (prerequisites[i].courseId == courseId)
        {
            if (findRegistration(studentId, prerequisites[i].prerequisiteId) == -1)
            {
                return false;
            }
        }
    }
    return true;
}
int promoteWaitlistedStudent(int courseId)
{
    int courseIndex = findCourseLinear(courseId);
    if (courseIndex == -1)
    {
        return -1;
    }
    while (courses[courseIndex].enrolled < courses[courseIndex].capacity)
    {
        QueueNode* current = waitFront;
        QueueNode* previous = nullptr;
        while (current != nullptr && current->courseId != courseId)
        {
            previous = current;
            current = current->next;
        }
        if (current == nullptr)
        {
            return -1;
        }
        int studentId = current->studentId;
        if (previous == nullptr)
        {
            waitFront = current->next;
        }
        else
        {
            previous->next = current->next;
        }
        if (waitRear == current)
        {
            waitRear = previous;
        }
        delete current;
        if (findStudentLinear(studentId) != -1 &&
            findRegistration(studentId, courseId) == -1 &&
            hasAllPrerequisites(studentId, courseId))
        {
            addRegistrationRecord(studentId, courseId);
            cout << "Waitlisted student " << studentId
                 << " has been registered automatically.\n";
            return studentId;
        }
        cout << "Skipped an invalid or ineligible waitlist entry.\n";
    }
    return -1;
}
void registerStudent()
{
    int studentId = readInt("Enter student ID: ");
    if (findStudentLinear(studentId) == -1)
    {
        cout << "Student does not exist.\n";
        return;
    }
    int courseId = readInt("Enter course ID: ");
    int index = findCourseLinear(courseId);
    if (index == -1)
    {
        cout << "Course does not exist.\n";
        return;
    }
    if (findRegistration(studentId, courseId) != -1)
    {
        cout << "Student is already registered in this course.\n";
        return;
    }
    if (isAlreadyWaiting(studentId, courseId))
    {
        cout << "Student is already on the waitlist.\n";
        return;
    }
    if (!hasAllPrerequisites(studentId, courseId))
    {
        cout << "Student must register in all prerequisite courses first.\n";
        return;
    }
    if (courses[index].enrolled >= courses[index].capacity)
    {
        enqueueWaitlist(studentId, courseId);
        cout << "Course is full. Student added to the waitlist.\n";
        return;
    }
    addRegistrationRecord(studentId, courseId);
    pushAction({studentId, courseId, true, -1});
    cout << "Registration completed successfully.\n";
}
void dropRegistration()
{
    int studentId = readInt("Enter student ID: ");
    int courseId = readInt("Enter course ID to drop: ");
    if (!removeRegistrationRecord(studentId, courseId))
    {
        cout << "Registration record not found.\n";
        return;
    }
    int promotedId = promoteWaitlistedStudent(courseId);
    pushAction({studentId, courseId, false, promotedId});
    cout << "Registration dropped successfully.\n";
}
void undoLastAction()
{
    if (isStackEmpty())
    {
        cout << "No action available to undo.\n";
        return;
    }
    Action action = popAction();
    if (action.wasRegistration)
    {
        if (removeRegistrationRecord(action.studentId, action.courseId))
        {
            promoteWaitlistedStudent(action.courseId);
            cout << "Last registration action undone.\n";
        }
        else
        {
            cout << "Could not undo this registration.\n";
        }
    }
    else
    {
        int courseIndex = findCourseLinear(action.courseId);
        if (findStudentLinear(action.studentId) == -1 || courseIndex == -1)
        {
            cout << "Cannot undo because the student or course no longer exists.\n";
            return;
        }
        if (findRegistration(action.studentId, action.courseId) != -1)
        {
            cout << "Student is already registered.\n";
            return;
        }
        if (action.promotedStudentId != -1)
        {
            removeRegistrationRecord(action.promotedStudentId, action.courseId);
            enqueueFront(action.promotedStudentId, action.courseId);
        }
        if (courses[courseIndex].enrolled < courses[courseIndex].capacity &&
            hasAllPrerequisites(action.studentId, action.courseId))
        {
            addRegistrationRecord(action.studentId, action.courseId);
            cout << "Last drop action undone.\n";
        }
        else
        {
            cout << "Cannot restore the dropped registration.\n";
            if (action.promotedStudentId != -1)
            {
                removeWaitlistEntry(action.promotedStudentId, action.courseId);
                addRegistrationRecord(action.promotedStudentId, action.courseId);
            }
        }
    }
}
bool isCourseOnWaitlist(int courseId)
{
    QueueNode* current = waitFront;
    while (current != nullptr)
    {
        if (current->courseId == courseId)
        {
            return true;
        }
        current = current->next;
    }
    return false;
}
void deleteCourse()
{
    int id = readInt("Enter course ID to delete: ");
    int index = findCourseLinear(id);
    if (index == -1)
    {
        cout << "Course not found.\n";
        return;
    }
    if (courses[index].enrolled > 0 || isCourseOnWaitlist(id))
    {
        cout << "Cannot delete this course. It has registrations or waitlisted students.\n";
        return;
    }
    for (int i = 0; i < prerequisiteCount; )
    {
        if (prerequisites[i].prerequisiteId == id ||
            prerequisites[i].courseId == id)
        {
            for (int j = i; j < prerequisiteCount - 1; j++)
            {
                prerequisites[j] = prerequisites[j + 1];
            }
            prerequisiteCount--;
        }
        else
        {
            i++;
        }
    }
    removeActionsForCourse(id);
    courseRoot = deleteTreeNode(courseRoot, id);
    for (int i = index; i < courseCount - 1; i++)
    {
        courses[i] = courses[i + 1];
    }
    courseCount--;
    cout << "Course and its prerequisite relationships deleted.\n";
}
void displayRegistrations()
{
    if (registrationCount == 0)
    {
        cout << "No registrations found.\n";
        return;
    }
    cout << "\n---------- REGISTRATION RECORDS ----------\n";
    for (int i = 0; i < registrationCount; i++)
    {
        int studentIndex = findStudentLinear(registrations[i].studentId);
        int courseIndex = findCourseLinear(registrations[i].courseId);
        cout << "Student ID: " << registrations[i].studentId;
        if (studentIndex != -1)
        {
            cout << " | Student: " << students[studentIndex].name;
        }
        cout << "\nCourse ID: " << registrations[i].courseId;
        if (courseIndex != -1)
        {
            cout << " | Course: " << courses[courseIndex].title;
        }
        cout << "\n------------------------------------------\n";
    }
}
void printLine()
{
    cout << "============================================================\n";
}
void printSubLine()
{
    cout << "------------------------------------------------------------\n";
}
void showMainMenu()
{
    cout << "\nUNIVERSITY COURSE REGISTRATION SYSTEM\n";
    cout << "MAIN MENU\n\n";
    cout << "[1] Student Management\n";
    cout << "[2] Course Management\n";
    cout << "[3] Registration Management\n";
    cout << "[4] Course Prerequisites\n";
    cout << "[0] Exit\n";
}
void studentManagementMenu()
{
    int choice;
    do
    {
        cout << "\n";
        printLine();
        cout << "                  STUDENT MANAGEMENT\n";
        printLine();
        cout << "  [1]  Add Student\n";
        cout << "  [2]  Display Students\n";
        cout << "  [3]  Search Student (Linear Search)\n";
        cout << "  [4]  Update Student\n";
        cout << "  [5]  Delete Student\n";
        cout << "  [6]  Sort Students (Bubble Sort)\n";
        cout << "  [7]  Search Student (Binary Search)\n";
        printSubLine();
        cout << "  [0]  Back to Main Menu\n";
        printLine();
        choice = readInt("  Select an option: ");
        switch (choice)
        {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3:
                if (studentCount == 0)
                {
                    cout << "No students have been added yet.\n";
                }
                else searchStudent();
                break;
            case 4:
                if (studentCount == 0)
                {
                    cout << "No students available to update.\n";
                }
                else updateStudent();
                break;
            case 5:
                if (studentCount == 0)
                {
                    cout << "No students available to delete.\n";
                }
                else deleteStudent();
                break;
            case 6:
                if (studentCount == 0)
                {
                    cout << "No students available to sort.\n";
                }
                else bubbleSortStudents();
                break;
            case 7:
                if (studentCount == 0)
                {
                    cout << "No students available to search.\n";
                }
                else binarySearchStudentMenu();
                break;
            case 0: break;
            default: cout << "Invalid choice. Please select an option from the menu.\n";
        }
    } while (choice != 0);
}
void courseManagementMenu()
{
    int choice;
    do
    {
        cout << "\n";
        printLine();
        cout << "                   COURSE MANAGEMENT\n";
        printLine();
        cout << "  [1]  Add Course\n";
        cout << "  [2]  Display Courses\n";
        cout << "  [3]  Update Course\n";
        cout << "  [4]  Search Course (Binary Search Tree)\n";
        cout << "  [5]  Display Course Tree (In-order)\n";
        cout << "  [6]  Sort Courses (Insertion Sort)\n";
        cout << "  [7]  Delete Course\n";
        printSubLine();
        cout << "  [0]  Back to Main Menu\n";
        printLine();
        choice = readInt("  Select an option: ");
        switch (choice)
        {
            case 1: addCourse(); break;
            case 2: displayCourses(); break;
            case 3:
                if (courseCount == 0)
                {
                    cout << "No courses available to update.\n";
                }
                else updateCourse();
                break;
            case 4:
                if (courseCount == 0)
                {
                    cout << "No courses available to search.\n";
                }
                else searchCourseUsingTree();
                break;
            case 5: displayCourseTree(); break;
            case 6:
                if (courseCount == 0)
                {
                    cout << "No courses available to sort.\n";
                }
                else insertionSortCourses();
                break;
            case 7:
                if (courseCount == 0)
                {
                    cout << "No courses available to delete.\n";
                }
                else deleteCourse();
                break;
            case 0: break;
            default: cout << "Invalid choice. Please select an option from the menu.\n";
        }
    } while (choice != 0);
}
void registrationManagementMenu()
{
    int choice;
    do
    {
        cout << "\n";
        printLine();
        cout << "               REGISTRATION MANAGEMENT\n";
        printLine();
        cout << "  [1]  Register Student in Course\n";
        cout << "  [2]  Drop Course Registration\n";
        cout << "  [3]  Undo Last Action (Stack)\n";
        cout << "  [4]  Display Registrations\n";
        cout << "  [5]  Display Course Waitlist (Queue)\n";
        printSubLine();
        cout << "  [0]  Back to Main Menu\n";
        printLine();
        choice = readInt("  Select an option: ");
        switch (choice)
        {
            case 1:
                if (studentCount == 0)
                {
                    cout << "No students available. Add a student first.\n";
                }
                else if (courseCount == 0) cout << "No courses available. Add a course first.\n";
                else registerStudent();
                break;
            case 2:
                if (registrationCount == 0)
                {
                    cout << "No registrations available to drop.\n";
                }
                else dropRegistration();
                break;
            case 3: undoLastAction(); break;
            case 4: displayRegistrations(); break;
            case 5: displayWaitlist(); break;
            case 0: break;
            default: cout << "Invalid choice. Please select an option from the menu.\n";
        }
    } while (choice != 0);
}
void prerequisiteMenu()
{
    int choice;
    do
    {
        cout << "\n";
        printLine();
        cout << "                 COURSE PREREQUISITES\n";
        printLine();
        cout << "  [1]  Add Course Prerequisite\n";
        cout << "  [2]  Display Prerequisite Graph\n";
        printSubLine();
        cout << "  [0]  Back to Main Menu\n";
        printLine();
        choice = readInt("  Select an option: ");
        switch (choice)
        {
            case 1:
                if (courseCount < 2)
                {
                    cout << "Add at least two courses first.\n";
                }
                else addPrerequisite();
                break;
            case 2: displayGraph(); break;
            case 0: break;
            default: cout << "Invalid choice. Please select an option from the menu.\n";
        }
    } while (choice != 0);
}
void cleanup()
{
    delete[] students;
    delete[] courses;
    delete[] registrations;
    delete[] prerequisites;
    students = nullptr;
    courses = nullptr;
    registrations = nullptr;
    prerequisites = nullptr;
    deleteTree(courseRoot);
    courseRoot = nullptr;
    freeWaitlist();
}
int main()
{
    students = new Student[studentCapacity];
    courses = new Course[courseCapacity];
    registrations = new Registration[registrationCapacity];
    prerequisites = new Prerequisite[prerequisiteCapacity];
    int choice;
    do
    {
        showMainMenu();
        choice = readInt("Enter your choice: ");
        switch (choice)
        {
            case 1: studentManagementMenu(); break;
            case 2: courseManagementMenu(); break;
            case 3: registrationManagementMenu(); break;
            case 4: prerequisiteMenu(); break;
            case 0: cout << "\nThank you for using the University Course Registration System.\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);
    cleanup();
    return 0;
}
