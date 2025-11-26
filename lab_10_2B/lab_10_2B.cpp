#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>

using namespace std;

enum Specialty { COMPUTER_SCIENCE, INF_TECH, MATH_ECON, PHYS_INF, LAB_TEACH };

string SpecialtyToString(Specialty s) {
    switch (s) {
    case COMPUTER_SCIENCE: return "Computer Science";
    case INF_TECH: return "Informatics";
    case MATH_ECON: return "Math & Economics";
    case PHYS_INF: return "Physics & Informatics";
    case LAB_TEACH: return "Labor Training";
    default: return "Unknown";
    }
}

union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student {
    string surname;
    int course;
    Specialty specialty;
    int physicsGrade;
    int mathGrade;
    ThirdGrade thirdGrade;
};

void InputStudent(Student& s) {
    cout << "Student surname: ";
    cin >> s.surname;

    while (true) {
        cout << "Course (1-6): ";
        cin >> s.course;
        if (s.course >= 1 && s.course <= 6) break;
        cout << "Invalid value! Try again.\n";
    }

    int sp;
    while (true) {
        cout << "Specialty (0-Computer Science, 1-Informatics, 2-Math & Economics, 3-Physics & Informatics, 4-Labor Training): ";
        cin >> sp;
        if (sp >= 0 && sp <= 4) {
            s.specialty = static_cast<Specialty>(sp);
            break;
        }
        cout << "Invalid value! Try again.\n";
    }

    while (true) {
        cout << "Physics grade (0-100): ";
        cin >> s.physicsGrade;
        if (s.physicsGrade >= 0 && s.physicsGrade <= 100) break;
    }

    while (true) {
        cout << "Math grade (0-100): ";
        cin >> s.mathGrade;
        if (s.mathGrade >= 0 && s.mathGrade <= 100) break;
    }

    int grade;
    switch (s.specialty) {
    case COMPUTER_SCIENCE:
        while (true) {
            cout << "Programming grade (0-100): ";
            cin >> grade;
            if (grade >= 0 && grade <= 100) break;
        }
        s.thirdGrade.programming = grade;
        break;
    case INF_TECH:
        while (true) {
            cout << "Numerical Methods grade (0-100): ";
            cin >> grade;
            if (grade >= 0 && grade <= 100) break;
        }
        s.thirdGrade.numericalMethods = grade;
        break;
    default:
        while (true) {
            cout << "Pedagogy grade (0-100): ";
            cin >> grade;
            if (grade >= 0 && grade <= 100) break;
        }
        s.thirdGrade.pedagogy = grade;
        break;
    }
}

void PrintStudents(Student* arr, int n) {
    cout << left << setw(5) << "No"
        << setw(15) << "Surname"
        << setw(7) << "Course"
        << setw(25) << "Specialty"
        << setw(10) << "Physics"
        << setw(10) << "Math"
        << setw(10) << "Prog."
        << setw(15) << "Num. Methods"
        << setw(10) << "Pedagogy" << endl;

    for (int i = 0; i < n; i++) {
        cout << setw(5) << i + 1
            << setw(15) << arr[i].surname
            << setw(7) << arr[i].course
            << setw(25) << SpecialtyToString(arr[i].specialty)
            << setw(10) << arr[i].physicsGrade
            << setw(10) << arr[i].mathGrade;

        if (arr[i].specialty == COMPUTER_SCIENCE) {
            cout << setw(10) << arr[i].thirdGrade.programming
                << setw(15) << ""
                << setw(10) << "";
        }
        else if (arr[i].specialty == INF_TECH) {
            cout << setw(10) << ""
                << setw(15) << arr[i].thirdGrade.numericalMethods
                << setw(10) << "";
        }
        else {
            cout << setw(10) << ""
                << setw(15) << ""
                << setw(10) << arr[i].thirdGrade.pedagogy;
        }
        cout << endl;
    }
}

int GetProfileGrade(const Student& s) {
    switch (s.specialty) {
    case COMPUTER_SCIENCE: return s.thirdGrade.programming;
    case INF_TECH: return s.thirdGrade.numericalMethods;
    default: return s.thirdGrade.pedagogy;
    }
}

void PhysicalSort(Student* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            bool swapFlag = false;
            if (arr[i].course > arr[j].course)
                swapFlag = true;
            else if (arr[i].course == arr[j].course) {
                if (GetProfileGrade(arr[i]) < GetProfileGrade(arr[j]))
                    swapFlag = true;
                else if (GetProfileGrade(arr[i]) == GetProfileGrade(arr[j])) {
                    if (arr[i].surname < arr[j].surname)
                        swapFlag = true;
                }
            }
            if (swapFlag) swap(arr[i], arr[j]);
        }
    }
}

void IndexSort(Student* arr, int n, int* index) {
    for (int i = 0; i < n; i++) index[i] = i;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int a = index[i], b = index[j];
            bool swapFlag = false;
            if (arr[a].course > arr[b].course)
                swapFlag = true;
            else if (arr[a].course == arr[b].course) {
                if (GetProfileGrade(arr[a]) < GetProfileGrade(arr[b]))
                    swapFlag = true;
                else if (GetProfileGrade(arr[a]) == GetProfileGrade(arr[b])) {
                    if (arr[a].surname > arr[b].surname)
                        swapFlag = true;
                }
            }
            if (swapFlag) swap(index[i], index[j]);
        }
    }
}

int BinarySearch(Student* arr, int n, const string& surname, int course, int profileGrade) {
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        int midGrade = GetProfileGrade(arr[mid]);
        if (arr[mid].course < course || (arr[mid].course == course && midGrade < profileGrade) ||
            (arr[mid].course == course && midGrade == profileGrade && arr[mid].surname < surname)) {
            left = mid + 1;
        }
        else if (arr[mid].course > course || (arr[mid].course == course && midGrade > profileGrade) ||
            (arr[mid].course == course && midGrade == profileGrade && arr[mid].surname > surname)) {
            right = mid - 1;
        }
        else {
            return mid; 
        }
    }
    return -1; 
}

void Menu() {
    int n;
    cout << "Number of students: ";
    cin >> n;

    Student* students = new Student[n];

    for (int i = 0; i < n; i++) {
        cout << "\nStudent #" << i + 1 << ":\n";
        InputStudent(students[i]);
    }

    int choice;
    do {
        cout << "\nMenu:\n";
        cout << "1. Print student list\n";
        cout << "2. Physical sort\n";
        cout << "3. Index sort\n";
        cout << "4. Binary search\n";
        cout << "0. Exit\n";
        cout << "Your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            PrintStudents(students, n);
            break;
        case 2:
            PhysicalSort(students, n);
            cout << "Array physically sorted.\n";
            break;
        case 3: {
            int* index = new int[n];
            IndexSort(students, n, index);
            cout << "Index array:\n";
            for (int i = 0; i < n; i++)
                cout << index[i] << " ";
            cout << endl;
            delete[] index;
            break;
        }
        case 4: {
            string surname;
            int course, grade;
            cout << "Enter student surname: "; cin >> surname;
            cout << "Course: "; cin >> course;
            cout << "Profile subject grade: "; cin >> grade;
            int idx = BinarySearch(students, n, surname, course, grade);
            if (idx != -1) cout << "Student found: " << students[idx].surname << endl;
            else cout << "Student not found.\n";
            break;
        }
        case 0:
            cout << "Exit.\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    delete[] students;
}

int main() {
    Menu();
    return 0;
}
