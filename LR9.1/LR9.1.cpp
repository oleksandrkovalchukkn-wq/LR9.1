#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

enum Major {
    COMPUTER_SCIENCE,
    INFORMATICS,
    MATH_ECONOMICS,
    PHYSICS_INFO,
    MANUAL_TRAINING
};

union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student {
    string lastName;
    int year;
    Major major;
    int physicsGrade;
    int mathGrade;
    ThirdGrade thirdGrade;
};

struct GoodGradesCount {
    int physics = 0;
    int math = 0;
    int thirdSubject = 0;
};

void inputStudentsData(Student* students, int size) {
    for (int i = 0; i < size; ++i) {
        cout << "\n--- Entering data for student #" << i + 1 << " ---" << endl;
        cout << "Last name: ";
        cin >> students[i].lastName;

        cout << "Year of study: ";
        cin >> students[i].year;

        cout << "Major (0 - Comp. Science, 1 - Informatics, 2 - Math & Econ, 3 - Physics & Info, 4 - Manual Training): ";
        int majorInput;
        cin >> majorInput;
        students[i].major = static_cast<Major>(majorInput);

        cout << "Physics grade (1-5): ";
        cin >> students[i].physicsGrade;

        cout << "Math grade (1-5): ";
        cin >> students[i].mathGrade;

        switch (students[i].major) {
        case COMPUTER_SCIENCE:
            cout << "Programming grade: ";
            cin >> students[i].thirdGrade.programming;
            break;
        case INFORMATICS:
            cout << "Numerical methods grade: ";
            cin >> students[i].thirdGrade.numericalMethods;
            break;
        case MATH_ECONOMICS:
        case PHYSICS_INFO:
        case MANUAL_TRAINING:
            cout << "Pedagogy grade: ";
            cin >> students[i].thirdGrade.pedagogy;
            break;
        }
    }
}

string getMajorName(Major major) {
    switch (major) {
    case COMPUTER_SCIENCE: return "Comp. Science";
    case INFORMATICS:      return "Informatics";
    case MATH_ECONOMICS:   return "Math & Econ.";
    case PHYSICS_INFO:     return "Physics & Info.";
    case MANUAL_TRAINING:  return "Manual Train.";
    default:               return "Unknown";
    }
}

void printStudentsTable(const Student* students, int size) {
    cout << "\n======================================================================================================================\n";
    cout << "|                                            STUDENTS PERFORMANCE TABLE                                              |\n";
    cout << "======================================================================================================================\n";
    cout << "| #  | Last Name     | Year | Major           | Physics | Math   | Program.   | Num. Meth. | Pedagogy   |\n";
    cout << "----------------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < size; ++i) {
        cout << "| " << setw(2) << left << i + 1 << " | "
            << setw(14) << left << students[i].lastName << "| "
            << setw(4) << left << students[i].year << " | "
            << setw(15) << left << getMajorName(students[i].major) << " | "
            << setw(7) << left << students[i].physicsGrade << " | "
            << setw(6) << left << students[i].mathGrade << " | ";

        if (students[i].major == COMPUTER_SCIENCE) {
            cout << setw(10) << left << students[i].thirdGrade.programming << " | "
                << setw(10) << left << "-" << " | "
                << setw(10) << left << "-" << " |\n";
        }
        else if (students[i].major == INFORMATICS) {
            cout << setw(10) << left << "-" << " | "
                << setw(10) << left << students[i].thirdGrade.numericalMethods << " | "
                << setw(10) << left << "-" << " |\n";
        }
        else {
            cout << setw(10) << left << "-" << " | "
                << setw(10) << left << "-" << " | "
                << setw(10) << left << students[i].thirdGrade.pedagogy << " |\n";
        }
    }
    cout << "======================================================================================================================\n";
}

// task 1
double calculateLowestAverageScore(const Student* students, int size) {
    if (size == 0) return 0.0;

    double minAverage = std::numeric_limits<double>::max();

    for (int i = 0; i < size; ++i) {
        int sum = students[i].physicsGrade + students[i].mathGrade;

        if (students[i].major == COMPUTER_SCIENCE) {
            sum += students[i].thirdGrade.programming;
        }
        else if (students[i].major == INFORMATICS) {
            sum += students[i].thirdGrade.numericalMethods;
        }
        else {
            sum += students[i].thirdGrade.pedagogy;
        }

        double average = static_cast<double>(sum) / 3.0;
        if (average < minAverage) {
            minAverage = average;
        }
    }
    return minAverage;
}

// task 2
GoodGradesCount countGoodGrades(const Student* students, int size) {
    GoodGradesCount counts;
    const int GOOD_GRADE = 4;

    for (int i = 0; i < size; ++i) {
        if (students[i].physicsGrade == GOOD_GRADE) counts.physics++;
        if (students[i].mathGrade == GOOD_GRADE) counts.math++;

        if (students[i].major == COMPUTER_SCIENCE && students[i].thirdGrade.programming == GOOD_GRADE) {
            counts.thirdSubject++;
        }
        else if (students[i].major == INFORMATICS && students[i].thirdGrade.numericalMethods == GOOD_GRADE) {
            counts.thirdSubject++;
        }
        else if ((students[i].major == MATH_ECONOMICS || students[i].major == PHYSICS_INFO || students[i].major == MANUAL_TRAINING)
            && students[i].thirdGrade.pedagogy == GOOD_GRADE) {
            counts.thirdSubject++;
        }
    }
    return counts;
}

int main() {
    int studentsCount;
    cout << "Enter the number of students: ";
    cin >> studentsCount;

    if (studentsCount <= 0) {
        cout << "Number of students must be greater than zero!" << endl;
        return 1;
    }

    Student* studentsArray = new Student[studentsCount];

    inputStudentsData(studentsArray, studentsCount);
    printStudentsTable(studentsArray, studentsCount);

    double minAvg = calculateLowestAverageScore(studentsArray, studentsCount);
    cout << "\n[Task 1] Lowest average score among students: " << fixed << setprecision(2) << minAvg << endl;

    GoodGradesCount goodGrades = countGoodGrades(studentsArray, studentsCount);
    cout << "[Task 2] Number of 'good' grades (4):\n";
    cout << " - Physics: " << goodGrades.physics << "\n";
    cout << " - Mathematics: " << goodGrades.math << "\n";
    cout << " - Profile subject (Programming/Num.Methods/Pedagogy): " << goodGrades.thirdSubject << "\n";

   
    delete[] studentsArray;
    return 0;
}