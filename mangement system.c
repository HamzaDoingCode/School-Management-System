#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STUDENT 110
// -------------------Functions prototypes---------------------
// For student module
void studentModule(int);
void getStudentData();
void updateStudentData();
void addStudent(int);
void showStudent();
void already();
void updateStudentInfo();
void deleteStudent();

// For attendance module
void AttendanceModule();
void updateAttendance();
void checkAttendance();
void viewStudentAttendance(int);

// For Exam Module
void examModule();
void getStudentMarks();
void updateStudentMarks();
void addMarks();
void updateMarks();
void showMarks();
void calculateGrade();
void viewStudentMarks(int);

// For Curriculum Module
void curriculumModule();
void getBookData();
void updateBookData();
void Books();
void DeleteBook(int i);

// For Teachers Module
void teachersModule();
void getTeachersData();
void updateTeachersData();
void manageTeachers();
void updateTeacherInfo();
void addTeacher();
void alreadyCheckForTeacher();
void deleteTeacher();
void showTeachers();
void updateTeacherAttendance();
void checkTeacherAttendance();

// For Finance Module
void financeModule();
void SalaryOfTeachers();
void feesofStudents();
void feesOf_A_student();
void salaryOf_A_teacher();
void updateSalary();
void updateFees();

// Others
void adminModule();
void getUsers();
void updateUsers();
void login();
void changePassword(int);

// Sturucture for students
struct student
{
    int id;
    char name[15];
    float percentage;
    char attendance[12];
    int grade;
    double fees;
};

// Sturucture for Teachers
struct teacher
{
    int id;
    char name[20];
    double salary;
    int class;
    char attendance[12];
};

// Sturucture for marks
struct mark
{
    int studentID; // FK → links to student.id
    int subjectID; // Which subject’s marks
    float marksObtained;
};

// Sturucture for books
struct Books
{
    int bookNO;
    char bookName[50];
    int grade;
};

// Sturucture for Users
struct user
{
    int userID;
    char username[20];
    char password[20];
    int role; // 1=Admin, 2=Teacher, 3=Student
    int classAssigned;
};

// Arrays Of Structures
struct student students[MAX_STUDENT] = {0};
struct mark marks[MAX_STUDENT * 4] = {0};
struct user users[MAX_STUDENT + 10 + 1] = {0};
struct Books books[80] = {0};
struct teacher teachers[60] = {0};

// Global Variables
int count = 0;         // To count Number of students
int bkcount = 0;       // To count Number of books
int marksCount = 0;    // To count Number of marks of students
int usersCount = 0;    // To count Total Number of users
int teachersCount = 0; // To count Total Number of teachers
int session = 3;
int loggedInUserID = -1;

int main()
{

    // loads all data at the start
    getStudentData();
    getBookData();
    getStudentMarks();
    getUsers();
    getTeachersData();

    while (1)
    {
        // Asks user id and password for displaying management system according to user's role
        login();

        switch (session)
        {
        case 0: // For session 0 management system is opened for an admin

            adminModule();
            break;
        case 1: // For session 1 management system is opened for a teacher

            teachersModule();
            break;
        case 2: // For session 2 management system is opened for a student

            studentModule(loggedInUserID);
            break;
        }
    }
    return 0; // returning from main
}

// -------------------Functions Definations---------------------

// ---------------Student Module--------------------
// ---------Functionalaties for Students---------------
void studentModule(int loggedInUserID)
{
    int choice;

    while (1)
    {
        printf("\n---- STUDENT MODULE ----\n");
        printf("1 - View Attendance\n");
        printf("2 - View Marks\n");
        printf("3 - Change Password\n");
        printf("4 - Logout\n");
        printf("5 - Exit from management system\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            viewStudentAttendance(loggedInUserID);
            break;

        case 2:
            viewStudentMarks(loggedInUserID);
            break;

        case 3:
            changePassword(loggedInUserID);
            break;
        case 4:
            printf("Logging out...\n");
            return;

        case 5:
            printf("Exiting from School management system\n");
            exit(0); // exiting from program

        default:
            printf("Invalid choice! Try again.\n");
        }
    }
}
// Function for vew attendance
void viewStudentAttendance(int sid)
{
    int found = 0;

    printf("\n--- Attendance Details ---\n");
    for (int i = 0; i < count; i++)
    {
        if (students[i].id == sid)
        {
            printf("ID: %d\n", students[i].id);
            printf("Name: %s\n", students[i].name);
            printf("Attendance: %s\n", students[i].attendance);
            found = 1;
            break;
        }
    }
    if (!found)
    {
        printf("\nNo attendance record found for student ID %d\n", sid);
    }
}
void viewStudentMarks(int sid)
{
    int found = 0;
    printf("\n--- Marks for Student ID %d ---\n", sid);
    for (int i = 0; i < marksCount; i++)
    {
        if (marks[i].studentID == sid)
        {
            printf("Subject %d : %.2f\n",
                   marks[i].subjectID,
                   marks[i].marksObtained);
            found = 1;
        }
    }

    if (!found)
    {
        printf("No marks found for this student.\n");
    }
}
void changePassword(int loggedInUserID)
{
    char pass[20];
    int found = 0;
    printf("Enter previous password:\n");
    scanf("%s", pass);
    for (int i = 0; i < usersCount; i++)
    {
        if ((strcmp(users[i].password, pass) == 0) && (users[i].userID == loggedInUserID))
        {
            found = 1;
            printf("Enter new password:\n");
            scanf("%s", pass);
            strcpy(users[i].password, pass);
            printf("Password updated successfully...\n");
            break;
        }
    }
    if (found == 0)
    {
        printf("Incorrect Password");
    }
    updateUsers();
}

// ---------Functionalaties for manager---------------
void manageStudent()
{
    int choice;
    while (1)
    {
        printf("----STUDENT MODULE----\n");
        printf("1- Addmission of a student\n");
        printf("2- Update student\n");
        printf("3- Delete student \n");
        printf("4- Show all student\n");
        printf("5- Go Back\n");
        printf("Enter Choice:\n");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1: // handles addmission of a student with in age limit
        {
            printf("---------------------\n"); // Display Grade and Age in tabular formatt
            printf("Grade\tAge\n");
            for (int grades = 1; grades <= 10; grades++)
            {
                printf("%d\t%d-%d\n", grades, grades + 4, grades + 5);
            }
            printf("---------------------\n");

            int age, grade;
            printf("Enter grade for admission of student\n> ");
            scanf("%d", &grade);
            printf("Enter age of Student\n> ");
            scanf("%d", &age);
            if ((age == 5 || age == 6) && grade == 1)
            {
                printf("Student is eligible for grade 1\n");
                addStudent(grade);
            }
            else if ((age == 6 || age == 7) && grade == 2)
            {
                printf("Student is eligible for grade 2\n");
                addStudent(grade);
            }
            else if ((age == 7 || age == 8) && grade == 3)
            {
                printf("Student is eligible for grade 3\n");
                addStudent(grade);
            }
            else if ((age == 8 || age == 9) && grade == 4)
            {
                printf("Student is eligible for grade 4\n");
                addStudent(grade);
            }
            else if ((age == 9 || age == 10) && grade == 5)
            {
                printf("Student is eligible for grade 5\n");
                addStudent(grade);
            }
            else if ((age == 10 || age == 11) && grade == 6)
            {
                printf("Student is eligible for grade 6\n");
                addStudent(grade);
            }
            else if ((age == 11 || age == 12) && grade == 7)
            {
                printf("Student is eligible for grade 7\n");
                addStudent(grade);
            }
            else if ((age == 12 || age == 13) && grade == 8)
            {
                printf("Student is eligible for grade 8\n");
                addStudent(grade);
            }
            else if ((age == 13 || age == 14) && grade == 9)
            {
                printf("Student is eligible for grade 9\n");
                addStudent(grade);
            }
            else if ((age == 14 || age == 15) && grade == 10)
            {
                printf("Student is eligible for grade 10\n");
                addStudent(grade);
            }
            else
            {
                printf("Student is not eligible for grade %d with age %d\n", grade, age);
            }
            break;
        }
        case 2:
        {
            updateStudentInfo();
            break;
        }
        case 3:
        {
            deleteStudent();
            break;
        }
        case 4:
            showStudent();
            break;
        case 5:
            return;
        default:
            printf("Enter a valid choice\n");
        }
    }
}
void showStudent()
{

    printf("----------STUDENTS DATA----------\n");
    if (count == 0)
    {
        printf("No student exist\n");
        return;
    }
    printf("ID\tNAME\tPERCENTAGE\tGRADE\n");
    printf("---------------------------------------\n");
    for (int i = 0; i < count; i++)
    {
        printf("%-5d %-15s %.2f\t%d\n", students[i].id, students[i].name, students[i].percentage, students[i].grade);
    }
}
void deleteStudent()
{
    int id, found = 0;
    printf("DELETING STUDENT\n");
    printf("---------------------\n");
    printf("Enter Student's ID you want to delete\n> ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++)
    {
        if (students[i].id == id)
        {
            found = 1;
            // shift all remaining records
            for (int j = i; j < count - 1; j++)
            {
                students[j] = students[j + 1];
            }
            count--;
            break;
        }
    }
    if (found == 1)
    {
        for (int i = 0; i < usersCount; i++)
        {
            if (users[i].userID == id)
            {
                found = 1;
                // shift all remaining records
                for (int j = i; j < usersCount - 1; j++)
                {
                    users[j] = users[j + 1];
                }
                usersCount--;
                break;
            }
        }
        printf("Student Deleted Succesfully\n");
    }
    if (found == 0)
    {
        printf("Not found\n");
    }
    updateStudentData(); // updates data in file also
    updateUsers();
}
void updateStudentInfo()
{

    printf("UPDATING STUDENT INFORMATION\n");
    printf("--------------------------------\n");
    int id, found = 0;
    printf("Enter id of student\n> ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++)
    {
        if (id == students[i].id)
        {
            printf("Enter student's name for %d id\n> ", id);
            scanf(" %[^\n]", students[i].name);
            printf("Enter student's percentage\n");
            scanf("%f", &students[i].percentage);
            printf("Enter class of the student\n> ");
            scanf("%d", &students[i].grade);
            strcpy(students[i].attendance, "present");
            printf("Enter new fees of the student\n> ");
            scanf("%lf", &students[i].fees);
            found = 1;
            break;
        }
    }
    if (found == 1)
    {
        for (int i = 0; i < usersCount; i++)
        {
            if (users[i].userID == id)
            {
                found = 1;
                printf("Enter New username for the student\n> ");
                scanf(" %[^\n]", users[i].username);
                printf("Enter New password for the student\n> ");
                scanf(" %[^\n]", users[i].password);
                users[i].classAssigned = students[i].grade;
                break;
            }
        }
        printf("Student updated successfully\n");
    }
    if (found == 0)
    {
        printf("Not found\n");
    }
    updateStudentData(); // updates data in file also
    updateUsers();
}
// Function for admission of a student
void addStudent(int grade)
{
    if (count == MAX_STUDENT)
    {
        printf("Max limit reached \n");
        return;
    }
    printf("Enter ID for new student\n> ");
    scanf("%d", &students[count].id);
    already();                                     // checks whether given is already taken or not
    users[usersCount].userID = students[count].id; // Also adds the id in user file.
    users[usersCount].role = 2;
    printf("ID for new student is:%d\n", students[count].id);

    printf("Enter student name\n> ");
    scanf(" %[^\n]", students[count].name);
    printf("Give username to new student\n> ");
    scanf(" %[^\n]", users[usersCount].username);
    printf("Enter password for student\n> ");
    scanf(" %[^\n]", users[usersCount].password);
    printf("Enter student's percentage of previous class\n> ");
    scanf("%f", &students[count].percentage);
    strcpy(students[count].attendance, "Present"); // Student is present until teacher marks him/her absent
    students[count].grade = grade;                 // adds the grade of student
    printf("Enter Fees of student\n> ");
    scanf("%lf", &students[count].fees);
    users[usersCount].classAssigned = grade;
    count++;
    usersCount++;
    printf("Student added successfully\n");
    updateStudentData(); // updating data in file
    updateUsers();
}
// checks given id is already exist or not
void already()
{
    int duplicate;
    do
    {
        duplicate = 0; // Assume that given id is unique
        for (int i = 0; i < count; i++)
        {
            if (students[count].id == students[i].id)
            {
                printf("The %d ID is already taken, Choose another id\n", students[count].id);
                scanf("%d", &students[count].id);
                duplicate = 1; // found duplicate
                break;         // breaks the loop immediately after finding duplicate and checks for next input
            }
        }

    } while (duplicate); // keeps rechecking till unique id is entered
}
// Function To get Data from file into Student Array
void getStudentData()
{
    FILE *fp = fopen("studentsData.txt", "r"); // open file in read mode to extract data from file into array of students
    if (fp == NULL)
    {
        printf("No records found. Add students first.\n");
        return;
    }

    int i = 0;
    count = 0;

    while (fscanf(fp, "%d,%14[^,],%f,%11[^,],%d,%lf\n", &students[i].id, students[i].name,
                  &students[i].percentage, students[i].attendance, &students[i].grade, &students[i].fees) == 6) // Checks whether, all of the fields are extracted or NOT
    {
        i++;
        count++; // increment count variable when succesfully reads data of each student
    }
    fclose(fp); // closing file after extracting all data
}
// Function To print Data from array into Student file
void updateStudentData()
{
    FILE *fp;
    const char *filename = "studentsData.txt";
    // If the file exists, its contents are truncated (deleted).
    // If the file does not exist, a new empty file is created.
    fp = fopen(filename, "w"); // open file in write mode to enter data from array into file

    // Check if fopen was successful
    if (fp == NULL)
    {
        printf("Error opening file %s\n", filename);
    }
    for (int i = 0; i < count; i++)
    {
        fprintf(fp, "%d,%s,%.2f,%s,%d,%.2lf\n", students[i].id, students[i].name, students[i].percentage, students[i].attendance, students[i].grade, students[i].fees);
    } // writes all records from array into file
    fclose(fp);
}

// ------------------ For Attendance Module ---------------------
// Works for update and check attendance
void AttendanceModule()
{
    int choice;
    while (1)
    {
        printf("----ATTENDANCE MODULE----\n");
        printf("1 - Add Attendance of students\n");
        printf("2 - Check Attendance\n");
        printf("3 - Go Back\n");
        printf("Enter Choice:\n> ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            updateAttendance();
            break;
        case 2:
            checkAttendance();
            break;
        case 3:
            return; // going back from Attendance module
        default:
            printf("Enter valid choice\n");
        }
    }
}
void checkAttendance()
{
    printf("--------Attendance Record Of Students---------------\n");
    printf("STUDENT ID\tATTENDANCE\n");

    for (int j = 1; j <= 10; j++)
    {
        printf("----------------------\n");
        printf("Class %d\n", j); // prints class
        printf("----------------------\n");

        int found = 0;

        for (int k = 0; k < count; k++) // Check ALL students
        {
            if (students[k].grade == j) // Prints attendance class wise
            {
                printf("%d\t\t", students[k].id);
                printf("%s\n", students[k].attendance);
                found = 1;
            }
        }

        if (found == 0)
        {
            printf("No students in this class.\n");
        }
    }
}

// Works for updating attendance report of students
void updateAttendance()
{
    printf("Enter IDs of absent students\n");
    printf("Enter 0 when finished.\n");

    while (1)
    {
        int id;
        printf("Enter ID\n> ");
        scanf("%d", &id);
        if (id == 0) // teacher finished
            break;

        int found = 0;

        // Mark that ID as absent
        for (int i = 0; i < count; i++)
        {
            if (students[i].id == id)
            {
                strcpy(students[i].attendance, "absent");
                found = 1;
                printf("Student with ID %d marked as absent\n", id);
                break;
            }
        }
        if (!found)
        {
            printf("ID %d not found! Try again.\n", id);
        }
    }
    updateStudentData(); // Updates changes in file also
}

// ------------------ For Curriculum  Module ---------------------
void curriculumModule()
{
    int choice;
    int class;
    while (1)
    {
        printf("--------CURRICULUM MODULE--------\n");
        printf("1- Display Curriculum\n");
        printf("2- Add Book in curriculum\n");
        printf("3- Delete book from curriculum\n");
        printf("4- Go back\n");
        printf("Enter Choice:\n> ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            getBookData();
            int displayChoice;
            printf("For All books enter 1\n");
            printf("For class wise books enter -1\n> ");
            scanf("%d", &displayChoice);

            if (displayChoice == 1)
            {
                printf("Book No.\tGrade\tBook Name\n");
                printf("------------------------------------------\n"); // Displays books in tabular format
                for (int i = 0; i < bkcount; i++)
                {
                    printf("%d\t\t%d\t%s\n", books[i].bookNO, books[i].grade, books[i].bookName);
                }
            }
            else if (displayChoice == -1)
            {
                printf("Enter class for its curriculum\n"); // inputs class
                scanf("%d", &class);
                printf("Book No.\tGrade\tBook Name\n");
                printf("------------------------------------------\n"); // Displays books in tabular format
                for (int i = 0; i < bkcount; i++)
                {
                    if (books[i].grade == class)
                    {
                        printf("%d\t\t%d\t%s\n", books[i].bookNO, books[i].grade, books[i].bookName);
                    }
                }
            }
            break;
        case 2:
        {
            printf("Enter book name:\n");
            scanf("%s", books[bkcount].bookName);
            printf("Enter grade of entered book:\n");
            scanf("%d", &books[bkcount].grade);
            books[bkcount].bookNO = bkcount + 1; // Assigns a book number to new book
            bkcount++;
            printf("Book added successfully\n");
            updateBookData();
            break;
        }
        case 3:
        {
            int sNo, found = 0;
            printf("Enter serial number of book you want to delete: ");
            scanf("%d", &sNo);
            for (int i = 0; i < bkcount; i++)
            {
                if (books[i].bookNO == sNo)
                {
                    found = 1;
                    // shift all remaining records
                    for (int j = i; j < bkcount - 1; j++)
                    {
                        books[j] = books[j + 1];
                    }
                    bkcount--;
                    break;
                }
            }
            if (found == 0)
            {
                printf("Not found\n");
            }
            updateBookData();
            break;
        }

        case 4:
            return; // going back from curriculum module
        default:
            printf("Enter valid choice\n");
        }
    }
}
// Extract book data from file into book array
void getBookData()
{
    FILE *fp = fopen("books.txt", "r"); // open file in read mode to extract data from file into array of books
    if (fp == NULL)
    {
        printf("No records found. Add some books first.\n");
        return;
    }
    bkcount = 0;
    int i = 0;

    while (fscanf(fp, "%d,%49[^,],%d\n", &books[i].bookNO, books[i].bookName,
                  &books[i].grade) == 3) // Checks whether, all of the fields are extracted or NOT
    {
        i++;
        bkcount++; // increment count variable when succesfully reads data of each book
    }
    fclose(fp); // closing file after extracting all data
}
// prints book data from array into file
void updateBookData()
{
    FILE *fp;
    const char *filename = "books.txt";
    // If the file exists, its contents are truncated (deleted).
    // If the file does not exist, a new empty file is created.
    fp = fopen(filename, "w"); // open file in write mode to enter data from array into file

    // Check if fopen was successful
    if (fp == NULL)
    {
        printf("There is an error in opening file %s\n", filename);
        return;
    }
    for (int i = 0; i < bkcount; i++)
    {
        fprintf(fp, "%d,%s,%d\n", books[i].bookNO, books[i].bookName, books[i].grade);
    } // writes all records from array into file
    fclose(fp);
}

// ------------------ For Exam Module ---------------------
void examModule()
{
    int choice;
    while (1)
    {
        printf("----EXAM MODULE----\n");
        printf("1- Add Marks\n");
        printf("2- Update Marks\n");
        printf("3- Calculate Grade\n");
        printf("4- Show Marks\n");
        printf("5- Go back\n");
        printf("Enter Choice:\n> ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            addMarks();
            break;
        case 2:
            updateMarks();
            break;
        case 3:
            calculateGrade();
            break;
        case 4:
            showMarks();
            break;
        case 5:
            return;
        default:
            printf("Enter valid choice\n");
        }
    }
}
void addMarks()
{

    int id, j = marksCount, found = 0;
    printf("Enter student id:\n");
    scanf("%d", &id);
    for (int i = 0; i < marksCount; i++)
    {
        if (marks[i].studentID == id)
        {
            printf("Student marks already exists\n");
            found = 1;
            break;
        }
    }
    if (found == 1)
    {
        return;
    }
    for (int i = j; i < j + 4; i++)
    {

        printf("Enter marks of Subject %d:\n", (i - j) + 1);
        scanf(" %f", &marks[i].marksObtained);
        marks[i].studentID = id;
        marks[i].subjectID = (i - j) + 1;
        marksCount++;
    }
    updateStudentMarks();
}
void updateMarks()
{

    int id, found = 0, j = marksCount;
    printf("Enter ID of student:");
    scanf("%d", &id);
    for (int i = 0; i < marksCount; i++)
    {
        if (marks[i].studentID == id)
        {
            found = 1;
            for (int k = 0; k < 4; k++)
            {

                printf("Enter marks of Subject %d:\n", k + 1);
                scanf(" %f", &marks[i + k].marksObtained);
            }
            break;
        }
    }
    if (found == 0)
    {
        printf("Student doesnt exist\n");
    }
    updateStudentMarks();
}
void showMarks()
{

    int found = 0, studentID;
    printf("Enter student ID:");
    scanf("%d", &studentID);
    printf("\nMarks for Student ID: %d\n", studentID);
    printf("----------------------------\n");
    printf("Subject ID | Marks Obtained\n");
    printf("----------------------------\n");

    for (int i = 0; i < marksCount; i++)
    {
        if (marks[i].studentID == studentID)
        {
            printf("%10d | %13.2f\n", marks[i].subjectID, marks[i].marksObtained);
            found = 1;
        }
    }

    if (!found)
    {
        printf("No marks found for student ID %d.\n", studentID);
    }

    printf("----------------------------\n");
}
void calculateGrade()
{
    {
        int id, found = 0;
        float sum = 0.0;
        printf("Enter ID of student:\n");
        scanf("%d", &id);
        for (int i = 0; i < marksCount; i++)
        {
            if (marks[i].studentID == id)
            {
                found = 1;
                for (int k = 0; k < 4; k++)
                {

                    sum += marks[i + k].marksObtained;
                }
                float average = sum / 4.0;
                printf("Average is:%.2f\n", average);
                if (average >= 90.0)
                {
                    printf("Grade is: A\n");
                    return;
                }
                else if (average >= 80.0)
                {
                    printf("Grade is: B\n");
                    return;
                }
                else if (average >= 70.0)
                {
                    printf("Grade is: C\n");
                    return;
                }
                else if (average >= 60.0)
                {
                    printf("Grade is: D\n");
                    return;
                }
                else
                {
                    printf("Grade is: F\n");
                    return;
                }
                return;
            }
        }
        if (found == 0)
        {
            printf("Student doesnt exist\n");
        }
        return;
    }
}

// Extract all data of student marks from file and paste it into array of student marks

void getStudentMarks()
{
    FILE *fp = fopen("marks.txt", "r"); // open file in read mode to extract data into array of marks
    if (fp == NULL)
    {
        printf("No records found. Add students first.\n");
        return;
    }

    int i = 0;
    marksCount = 0;

    while (fscanf(fp, "%d,%d,%f\n", &marks[i].studentID, &marks[i].subjectID,
                  &marks[i].marksObtained) == 3)
    {
        i++;
        marksCount++;
    }
    fclose(fp);
}

// Extract all data of student marks from array and paste it into file of student marks

void updateStudentMarks()
{
    FILE *fp;
    const char *filename = "marks.txt";
    // If the file exists, its contents are truncated (deleted).
    // If the file does not exist, a new empty file is created.
    fp = fopen(filename, "w");

    // Check if fopen was successful
    if (fp == NULL)
    {
        printf("Error opening file %s\n", filename);
    }
    for (int i = 0; i < marksCount; i++)
    {
        fprintf(fp, "%d,%d,%.2f\n", marks[i].studentID, marks[i].subjectID, marks[i].marksObtained);
    }
    fclose(fp);
}

// ------------------ For Finance Module ---------------------

void financeModule()
{
    int choice = 0;

    printf("---------- Finance Module ------------\n");
    while (choice != 7)
    {
        printf("1- View Salary of all teachers\n");
        printf("2- View salary of a particular teacher\n");
        printf("3- View fees of all students\n");
        printf("4- View fees of particular student\n");
        printf("5- Update salary\n");
        printf("6- Update fees\n");
        printf("7- Go back\n");
        printf("Enter choice\n> ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            SalaryOfTeachers();
            break;
        case 2:
            salaryOf_A_teacher();
            break;
        case 3:
            feesofStudents();
            break;
        case 4:
            feesOf_A_student();
            break;
        case 5:
            updateSalary();
            break;
        case 6:
            updateFees();
            break;
        case 7:
            return;

        default:
            printf("Enter a valid choice\n");
            break;
        }
    }
}
void SalaryOfTeachers()
{
    printf("----------------Teachers Salary-------------\n");
    printf("%-10s %-20s %10s\n", "ID", "Name", "Salary");
    printf("-----------------------------------------------\n");

    for (int i = 0; i < teachersCount; i++)
    {
        printf("%-10d %-20s %10.2lf\n",
               teachers[i].id,
               teachers[i].name,
               teachers[i].salary);
    }
}
void feesOf_A_student()
{
    int givenId, flag = 0;
    printf("Enter ID of a student\n> ");
    scanf("%d", &givenId);
    for (int i = 0; i < count; i++) // students id starting from 1
    {
        if (students[i].id == givenId) // check matching of an id
        {
            printf("%-10s %-20s %10s\n", "ID", "Name", "Fees");
            printf("-----------------------------------------------\n");

            printf("%-10d %-20s %12.2lf\n",
                   students[i].id, students[i].name, students[i].fees);

            printf("-----------------------------------------------\n");

            flag = 1;
            break;
        }
    }

    if (flag == 0)
    {
        printf("%d ID not found", givenId);
    }
}
void salaryOf_A_teacher()
{
    int givenId, flag = 0;
    printf("Enter ID of a teacher\n> "); // teachers id starting from 500
    scanf("%d", &givenId);
    for (int i = 0; i < teachersCount; i++)
    {
        if (teachers[i].id == givenId) // check matching of an id
        {
            printf("%-10s %-20s %10s\n", "ID", "Name", "Salary");
            printf("-----------------------------------------------\n");

            printf("%-10d %-20s %10.2lf\n",
                   teachers[i].id,
                   teachers[i].name,
                   teachers[i].salary);

            printf("-----------------------------------------------\n");

            flag = 1;
            break;
        }
    }

    if (flag == 0)
    {
        printf("%d ID not found\n", givenId);
    }
}
void feesofStudents()
{
    printf("----------------Students Fees-------------\n");
    int i = 0; // for index

    printf("%-10s %-20s %10s\n", "ID", "Name", "Fees");
    printf("-----------------------------------------------\n");
    while (i < count) // Prints fees of students in tabular format
    {
        printf("%-10d %-20s %12.2lf\n",
               students[i].id, students[i].name, students[i].fees);
        i++;
    }
}
void updateSalary()
{
    float increementSalary;
    printf("Enter the percentage by which you want to increase the salary:\n> ");
    scanf("%f", &increementSalary);

    for (int i = 0; i < teachersCount; i++)
    {
        teachers[i].salary += (teachers[i].salary * increementSalary / 100); // Increements salary by given percent
    }
    updateTeachersData(); // also updates changes in file

    printf("Salary of all teachers finally increased by %.2lf%%\n", increementSalary);
}
void updateFees()
{
    float increementFees;
    printf("Enter the percentage by which you want to increase the fees:\n> ");
    scanf("%f", &increementFees);

    for (int i = 0; i < count; i++)
    {
        students[i].fees += (students[i].fees * increementFees / 100); // Increements salary by given percent
    }
    updateStudentData(); // also updates changes in file
    printf("Fees of all students finally increased by %.2lf%%\n", increementFees);
}

// ------------------ For Teachers Module ---------------------
void teachersModule()
{
    int choice = 0;

    while (choice != 8)
    {
        printf("\n---- TEACHERS MODULE ----\n");
        printf("1 - Student attendance module\n");
        printf("2 - Student Exam module\n");
        printf("3 - View Student List\n");
        printf("4 - Logout\n");
        printf("5 - Exit from management system\n");
        printf("Enter choice\n> ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            AttendanceModule();
            break;
        case 2:
            examModule();
            break;
        case 3:
            showStudent();
            break;
        case 4:
            printf("Logging out...\n");
            return;
        case 5:
            printf("Exiting from School management system\n");
            exit(0);
        default:
            printf("Enter Valid choice\n");
        }
    }
}
// Extract all data of teachers from file and paste it into array of teachers
void getTeachersData()
{
    FILE *fp = fopen("teachers.txt", "r");
    if (fp == NULL)
    {
        printf("No records found. Add teachers first.\n");
        return;
    }

    teachersCount = 0;
    int i = 0;

    while (fscanf(fp, "%d,%20[^,],%lf,%d,%11[^\n]", &teachers[i].id,
                  teachers[i].name,
                  &teachers[i].salary,
                  &teachers[i].class,
                  teachers[i].attendance) == 5)
    {
        i++;
        teachersCount++;
    }
    fclose(fp);
}
void updateTeachersData()
{
    FILE *fp;
    const char *filename = "teachers.txt";
    // If the file exists, its contents are truncated (deleted).
    // If the file does not exist, a new empty file is created.
    fp = fopen(filename, "w");

    // Check if fopen was successful
    if (fp == NULL)
    {
        printf("Error opening file %s\n", filename);
    }
    for (int i = 0; i < teachersCount; i++)
    {
        fprintf(fp, "%d,%s,%.3lf,%d,%s\n", teachers[i].id,
                teachers[i].name,
                teachers[i].salary,
                teachers[i].class,
                teachers[i].attendance);
    }
    fclose(fp);
}
// ---------Functionalaties for manager---------------
void manageTeachers()
{
    int choice;
    while (1)
    {
        printf("----TEACHERS MODULE----\n");
        printf("1 - Add Teacher\n");
        printf("2 - Update teacher\n");
        printf("3 - Delete teacher \n");
        printf("4 - Show all teachers\n");
        printf("5 - Add Attendace of teachers\n");
        printf("6 - Check Attendance of teachers\n");
        printf("7 - Go Back\n");
        printf("Enter Choice:\n> ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            addTeacher();
            break;
        case 2:
            updateTeacherInfo();
            break;
        case 3:
            deleteTeacher();
            break;
        case 4:
            showTeachers();
            break;
        case 5:
            updateTeacherAttendance();
            break;
        case 6:
            checkTeacherAttendance();
            break;

        case 7:
            return;

        default:
            printf("Invalid choice! Try again.\n");
        }
    }
}
void checkTeacherAttendance()
{
    printf("--------Attendance Record Of Teachers---------------\n");
    printf("TEACHER ID\tATTENDANCE\n");

    for (int j = 1; j <= 10; j++)
    {
        printf("----------------------\n");
        printf("Class %d\n", j); // prints class
        printf("----------------------\n");

        int found = 0;

        for (int k = 0; k < teachersCount; k++) // Check ALL teachers
        {
            if (teachers[k].class == j) // Prints attendance class wise
            {
                printf("%d\t\t", teachers[k].id);
                printf("%s\n", teachers[k].attendance);
                found = 1;
            }
        }

        if (found == 0)
        {
            printf("No teacher assigned to this class.\n");
        }
    }
}
void updateTeacherAttendance()
{
    printf("Note: Teachers ID starts from 500 and have been taken till 549\n");
    printf("Enter IDs of absent teachers\n");
    printf("Enter 0 when finished.\n");

    while (1)
    {
        int id;
        printf("Enter ID\n> ");
        scanf("%d", &id);
        if (id == 0) // admin finished
            break;

        int found = 0;

        // Mark that ID as absent
        for (int i = 0; i < teachersCount; i++)
        {
            if (teachers[i].id == id)
            {
                strcpy(teachers[i].attendance, "absent");
                found = 1;
                printf("Teacher with ID %d marked as absent\n", id);
                break;
            }
        }
        if (!found)
        {
            printf("ID %d not found! Try again.\n", id);
        }
    }
    updateTeachersData(); // Updates changes in file also
}
void showTeachers()
{
    printf("----------------Teachers Data-------------\n");
    printf("%-10s %-20s %12s %-12s %10s\n", "ID", "Name", "Salary", "Attendance", "Class");
    printf("----------------------------------------------------------\n");

    for (int i = 0; i < teachersCount; i++)
    {
        printf("%-10d %-20s %12.2lf %-12s %10d\n", // ← Add space after %.2lf
               teachers[i].id,
               teachers[i].name,
               teachers[i].salary,
               teachers[i].attendance,
               teachers[i].class);
    }
}
void deleteTeacher()
{
    int id, found = 0;
    printf("DELETING TEACHER\n");
    printf("---------------------\n");
    printf("Enter teacher's ID you want to delete\n> ");
    scanf("%d", &id);
    for (int i = 0; i < teachersCount; i++)
    {
        if (teachers[i].id == id)
        {
            found = 1;
            // shift all remaining records
            for (int j = i; j < teachersCount - 1; j++)
            {
                teachers[j] = teachers[j + 1];
            }
            teachersCount--;
            break;
        }
    }
    // also updates the data from users file
    if (found == 1)
    {
        for (int i = 0; i < usersCount; i++)
        {
            if (users[i].userID == id)
            {
                found = 1;
                // shift all remaining records
                for (int j = i; j < usersCount - 1; j++)
                {
                    users[j] = users[j + 1];
                }
                usersCount--;
                break;
            }
        }
        printf("Teacher Deleted Succesfully\n");
    }
    if (found == 0)
    {
        printf("Not found\n");
    }
    updateTeachersData(); // updates data in file also
    updateUsers();
}
void updateTeacherInfo()
{

    printf("UPDATING TEACHER INFORMATION\n");
    printf("--------------------------------\n");
    int id, found = 0;
    printf("Enter id of teacher\n> ");
    scanf("%d", &id);
    for (int i = 0; i < teachersCount; i++)
    {
        if (id == teachers[i].id)
        {
            printf("Enter teacher's name for %d id\n> ", id);
            scanf(" %[^\n]", teachers[i].name);
            printf("Enter teacher's class\n> ");
            scanf("%d", &teachers[i].class);
            printf("Enter new salary of the teacher\n> ");
            scanf("%lf", &teachers[i].salary);
            strcpy(teachers[i].attendance, "present");
            found = 1;
            break;
        }
    }
    if (found == 1)
    {
        for (int i = 0; i < usersCount; i++)
        {
            if (users[i].userID == id)
            {
                found = 1;
                printf("Enter New username for the teacher\n> ");
                scanf(" %[^\n]", users[i].username);
                printf("Enter New password for the password\n> ");
                scanf(" %[^\n]", users[i].password);
                users[i].classAssigned = teachers[i].class;
                break;
            }
        }
        printf("Teacher updated successfully\n");
    }
    if (found == 0)
    {
        printf("Not found\n");
    }
    updateTeachersData(); // updates data in file also
    updateUsers();
}
void addTeacher()
{
    printf("NOTE: IDs for teachers starts from 500 and have been taken till 549\n");
    printf("Enter ID for new teacher\n> ");
    scanf("%d", &teachers[teachersCount].id);
    alreadyCheckForTeacher();                              // checks whether given is already taken or not
    users[usersCount].userID = teachers[teachersCount].id; // Also adds the id in user file.
    users[usersCount].role = 1;                            // assign role 1 to the teacher
    printf("ID for new teacher is:%d\n", teachers[teachersCount].id);

    printf("Enter teacher's name\n> ");
    scanf(" %[^\n]", teachers[teachersCount].name);
    printf("Give username to new teacher\n> ");
    scanf(" %[^\n]", users[usersCount].username);
    printf("Enter password for teacher\n> ");
    scanf(" %[^\n]", users[usersCount].password);

    printf("Enter class of the teacher\n> ");
    scanf("%d", &teachers[teachersCount].class);
    strcpy(teachers[teachersCount].attendance, "Present"); // teacher is present until admin marks him/her absent

    printf("Enter Salary of the teacher\n> ");
    scanf("%lf", &teachers[teachersCount].salary);
    users[usersCount].classAssigned = teachers[teachersCount].class;
    teachersCount++;
    usersCount++;
    printf("Teacher added successfully\n");
    updateTeachersData(); // updating data in file
    updateUsers();
}
void alreadyCheckForTeacher()
{
    int duplicate;
    do
    {
        duplicate = 0; // Assume that given id is unique
        for (int i = 0; i < teachersCount; i++)
        {
            if (teachers[teachersCount].id == teachers[i].id)
            {
                printf("The %d ID is already taken, Choose another id\n", teachers[teachersCount].id);
                scanf("%d", &teachers[teachersCount].id);
                duplicate = 1; // found duplicate
                break;         // breaks the loop immediately after finding duplicate and checks for next input
            }
        }

    } while (duplicate); // keeps rechecking till unique id is entered
}

// ---------------- Others ---------------
// Extract all data of users from array and paste it into file of users
void updateUsers()
{
    FILE *fp;
    const char *filename = "users.txt";
    // If the file exists, its contents are truncated (deleted).
    // If the file does not exist, a new empty file is created.
    fp = fopen(filename, "w");

    // Check if fopen was successful
    if (fp == NULL)
    {
        printf("Error opening file %s\n", filename);
    }
    for (int i = 0; i < usersCount; i++)
    {
        fprintf(fp, "%d,%s,%s,%d,%d\n", users[i].userID,
                users[i].username,
                users[i].password,
                users[i].role,
                users[i].classAssigned);
    }
    fclose(fp);
}
// Extract all data of users from file and paste it into array of users
void getUsers()
{
    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL)
    {
        printf("No records found. Add users first.\n");
        return;
    }

    usersCount = 0;
    int i = 0;
    while (fscanf(fp, "%d,%19[^,],%19[^,],%d,%d\n",
                  &users[i].userID,
                  users[i].username,
                  users[i].password,
                  &users[i].role,
                  &users[i].classAssigned) == 5) // Extract all of the data
    {
        i++;
        usersCount++;
    }
    fclose(fp);
}
void login()
{
    char username[20], password[20];
    int authenticated = 0;

    while (authenticated == 0)
    { // Loop while not authenticated
        printf("Enter username:\n> ");
        scanf("%19s", username);
        printf("Enter password:\n> ");
        scanf("%19s", password);

        for (int i = 0; i < usersCount; i++)
        {
            if ((strcmp(users[i].username, username) == 0) &&
                (strcmp(users[i].password, password) == 0)) // compares user name and password and ensures correct credentials
            {
                loggedInUserID = users[i].userID;
                if (users[i].role == 0) // checks role of the logged in user
                {
                    session = 0; // admin has logged in management system
                }
                else if (users[i].role == 1)
                {
                    session = 1; // Teacher has login management system
                }
                else if (users[i].role == 2)
                {
                    session = 2; // Student has logged in management system
                }
                authenticated = 1; // Set to 1 when credentials match
                break;
            }
        }

        if (authenticated == 0)
        {                                                       // credentials are invalid
            printf("Invalid credentials. Please try again.\n"); // repeatedly asks the user to enter valid credentials
        }
    }
}
void adminModule()
{
    int choice;
    while (1)
    {
        printf("\n---- ADMIN MODULE ----\n");
        printf("1 - Student Module\n");
        printf("2 - Curriculum Module\n");
        printf("3 - Exam Module\n");
        printf("4 - Finance Module\n");
        printf("5 - Teachers Module\n");
        printf("6 - Logout\n");
        printf("7 - Exit from management system\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            manageStudent(); // Opens manage student function for manager only
            break;
        case 2:
            curriculumModule(); // gives all access of curriculum module
            break;
        case 3:
            examModule(); // gives all access of exam module
            break;
        case 4:
            financeModule();
            break;
        case 5:
            manageTeachers();
            break;
        case 6:
            printf("Logging out...\n");
            return;
        case 7:
            printf("Exiting from School management system\n");
            exit(0);
        default:
            printf("Invalid choice! Try again.\n");
            break;
        }
    }
}
