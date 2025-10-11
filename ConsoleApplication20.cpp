 #include <iostream>
#include <string>
using namespace std;

class  DateSubject
{
public:
    string simple_Name_Subject;
    string name_Subject;
    int Number_of_hours;
    int Number_of_students_registered = 0;
    DateSubject(string simple_Name_Subject1, string name_Subject1, int Number_of_hours1) {

        simple_Name_Subject = simple_Name_Subject1;
        name_Subject = name_Subject1;
        Number_of_hours = Number_of_hours1;

    }
    void display()
    {
        cout << "-" << endl;
        cout << "Subject Code: " << simple_Name_Subject << endl;
        cout << "Subject Name: " << name_Subject << endl;
        cout << "Hours: " << Number_of_hours << endl;
        cout << "Registered Students: " << Number_of_students_registered << endl;
        cout << "-------------------------------" << endl;
    }
    void display_Subject_Code()
    {
        cout << simple_Name_Subject << "   ";

    }


private:


};


class Subjects
{
private:

    struct NodeSubjects
    {
        DateSubject value;
        NodeSubjects* next;
        NodeSubjects(const DateSubject& v) : value(v), next(nullptr) {};
    };

    NodeSubjects* head;

public:

    Subjects()
    {
        head = nullptr;
    }


    ~Subjects()
    {
        NodeSubjects* nodePtr = head;
        NodeSubjects* nextNode;
        while (nodePtr != nullptr)
        {
            nextNode = nodePtr->next;
            delete nodePtr;
            nodePtr = nextNode;
        }
    }
    void AddSubject(DateSubject Subject) {
        NodeSubjects* nodePtr = head;
        NodeSubjects* newNode;
        newNode = new NodeSubjects(Subject);

        if (head == nullptr) {
            head = newNode;
        }
        else {
            while (nodePtr->next) {
                nodePtr = nodePtr->next;
            }
            nodePtr->next = newNode;
        }
    }
    void DisplaySubjects()
    {
        if (head == nullptr)
        {
            cout << "No subjects available.\n";
            return;
        }

        NodeSubjects* nodePtr = head;
        while (nodePtr)
        {
            nodePtr->value.display();
            nodePtr = nodePtr->next;
        }
    }
    void DisplaySubjects_my()
    {
        if (head == nullptr)
        {
            cout << "No subjects available.\n";
            return;
        }

        NodeSubjects* nodePtr = head;
        while (nodePtr)
        {
            nodePtr->value.display_Subject_Code();
            nodePtr = nodePtr->next;
        }
    }
    DateSubject* findSubject(string name) {

        NodeSubjects* nodePtr = head;

        while (nodePtr)
        {
            if (nodePtr->value.name_Subject == name || nodePtr->value.simple_Name_Subject == name) {
                return &nodePtr->value;
            }
            nodePtr = nodePtr->next;
        }

        return nullptr;
    }


};


class  DateStudent
{
public:
    string name_Student;
    int Number_of_hours_my;
    Subjects Subjects_my;
    int Number_of_hours_working = 0;
    DateStudent(string name_Subject1, int Number_of_hours1) {


        name_Student = name_Subject1;
        Number_of_hours_my = Number_of_hours1;

    }
    void display()
    {

        cout << "Student Name: " << name_Student << endl;
        cout << "Hours: " << Number_of_hours_my << endl;
        cout << "Hours: " << Number_of_hours_working << endl;
        cout << "Subjects : ";
        Subjects_my.DisplaySubjects_my();

    }

private:



};

class Students
{
private:

    struct NodeStudent
    {
        DateStudent value;
        NodeStudent* next;
        NodeStudent(const DateStudent& v) : value(v), next(nullptr) {};
    };

    NodeStudent* head;

public:

    Students()
    {
        head = nullptr;
    }


    ~Students()
    {
        NodeStudent* nodePtr = head;
        NodeStudent* nextNode;
        while (nodePtr != nullptr)
        {
            nextNode = nodePtr->next;
            delete nodePtr;
            nodePtr = nextNode;
        }
    }
    void AddStudent(DateStudent Student) {
        NodeStudent* nodePtr = head;
        NodeStudent* newNode;
        newNode = new NodeStudent(Student);

        if (head == nullptr) {
            head = newNode;
        }
        else {
            while (nodePtr->next) {
                nodePtr = nodePtr->next;
            }
            nodePtr->next = newNode;
        }
    }
    DateStudent* findStudent(string name) {

        NodeStudent* nodePtr = head;

        while (nodePtr)
        {
            if (nodePtr->value.name_Student == name) {
                return &nodePtr->value;
            }
            nodePtr = nodePtr->next;
        }

        return nullptr;
    }






};


int main()
{
    Subjects list;
    Students students;
    int choice;



    do
    {
        cout << "\n1️⃣  Add New Subject";
        cout << "\n2️⃣  Display All Subjects";
        cout << "\n3️⃣  Add New Student";
        cout << "\n5️⃣  Register Student in Subject";
        cout << "\n6️⃣  Exit";
        cout << "\n-----------------------------------------------";
        cout << "\n👉  Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            string code, name;
            int hours;
            cout << "\nEnter subject code: ";
            cin >> code;
            cout << "Enter subject name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter number of hours: ";
            cin >> hours;
            DateSubject s(code, name, hours);
            list.AddSubject(s);
            cout << "\n✅ Subject added successfully!\n";
        }
        else if (choice == 2)
        {
            list.DisplaySubjects();
        }
        else if (choice == 3)
        {
            string name;
            cout << "\nEnter student name: ";
            cin.ignore();
            getline(cin, name);
            DateStudent s(name, 18);
            students.AddStudent(s);
            cout << "\n Student added successfully!\n";
        }

        else if (choice == 5)
        {
            string studentName, subjectCode;
            cout << "\nEnter student name: ";
            cin.ignore();
            getline(cin, studentName);


            DateStudent* student = students.findStudent(studentName);

            if (student == nullptr) {
                cout << " Student not found!\n";
                continue;
            }

            student->Subjects_my.DisplaySubjects_my();

            cout << "Do you want to add a subject for this student? (y/n): ";
            string _if;
            cin >> _if;

            if (_if == "y")
            {
                cout << "Available credit hours for student: " << student->Number_of_hours_my << endl;
                cout << "Available subjects:\n";
                list.DisplaySubjects();
                char choice;

                do {
                    string subjectCode;
                    cout << "Enter subject code: ";
                    cin >> subjectCode;

                    DateSubject* Sub = list.findSubject(subjectCode);

                    if (Sub == nullptr) {
                        cout << "Subject not found.\n";
                    }
                    else if (student->Subjects_my.findSubject(subjectCode) != nullptr) {
                        cout << "You are already registered in this subject.\n";
                    }
                    else {
                        if (student->Number_of_hours_my >= Sub->Number_of_hours) {
                            Sub->Number_of_students_registered++;
                            student->Number_of_hours_my -= Sub->Number_of_hours;
                            student->Number_of_hours_working += Sub->Number_of_hours;
                            student->Subjects_my.AddSubject(*Sub);
                            cout << "Subject added successfully!\n";
                        }
                        else {
                            cout << "Not enough credit hours.\n";
                        }
                    }

                    cout << "\nDo you want to add another subject? (y/n): ";
                    cin >> choice;

                } while (choice == 'y' || choice == 'Y');

                cout << "Registration process finished.\n";

            }
            else {

            }


        }
        else if (choice == 6)
        {
            cout << "\n Exiting... Goodbye!\n";
        }
        else
        {
            cout << "\n Invalid choice! Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}
