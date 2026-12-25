#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 50
#define SUBJECTS 5

struct Student {
    int rollNumber;
    char name[50];
    int marks[SUBJECTS];
    int total;
    float percentage;
    char grade;
};

int main() {
    struct Student s[MAX_STUDENTS];
    struct Student temp[MAX_STUDENTS];
    struct Student t;
    int count = 0;
    int choice = 0;
    int i, j, dup, roll, found, rank;
    char query[50];

    for (; choice != 5;) {
        printf("\n1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Rank List\n");
        printf("4. Search Student\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (count >= MAX_STUDENTS) {
                printf("Class limit reached.\n");
            } else {
                printf("Enter roll number: ");
                scanf("%d", &s[count].rollNumber);

                dup = 0;
                for (i = 0; i < count; i++) {
                    if (s[i].rollNumber == s[count].rollNumber) {
                        dup = 1;
                    }
                }

                if (dup == 1) {
                    printf("Roll number already exists.\n");
                } else {
                    printf("Enter name: ");
                    scanf(" %49[^\n]", s[count].name);

                    s[count].total = 0;
                    for (i = 0; i < SUBJECTS; i++) {
                        printf("Enter subject %d marks (0-100): ", i + 1);
                        scanf("%d", &s[count].marks[i]);
                        if (s[count].marks[i] < 0 || s[count].marks[i] > 100) {
                            printf("Invalid marks. Enter between 0 and 100.\n");
                            i--;
                        } else {
                            s[count].total = s[count].total + s[count].marks[i];
                        }
                    }

                    s[count].percentage = (float)s[count].total / SUBJECTS;

                    if (s[count].percentage >= 90.0f) s[count].grade = 'A';
                    else if (s[count].percentage >= 80.0f) s[count].grade = 'B';
                    else if (s[count].percentage >= 70.0f) s[count].grade = 'C';
                    else if (s[count].percentage >= 60.0f) s[count].grade = 'D';
                    else if (s[count].percentage >= 50.0f) s[count].grade = 'E';
                    else s[count].grade = 'F';

                    count++;
                    printf("Student added.\n");
                }
            }
        } else if (choice == 2) {
            if (count == 0) {
                printf("No student records available.\n");
            } else {
                printf("\nRoll\tName\t\tTotal\tPercentage\tGrade\n");
                for (i = 0; i < count; i++) {
                    printf("%d\t%-15s\t%d\t%.2f%%\t\t%c\n",
                           s[i].rollNumber, s[i].name, s[i].total, s[i].percentage, s[i].grade);
                }
            }
        } else if (choice == 3) {
            if (count == 0) {
                printf("No student records to rank.\n");
            } else {
                for (i = 0; i < count; i++) {
                    temp[i] = s[i];
                }

                for (i = 0; i < count - 1; i++) {
                    for (j = i + 1; j < count; j++) {
                        if (temp[j].percentage > temp[i].percentage) {
                            t = temp[i];
                            temp[i] = temp[j];
                            temp[j] = t;
                        }
                    }
                }

                rank = 1;
                printf("\nRank\tRoll\tName\t\tPercentage\tGrade\n");
                for (i = 0; i < count; i++) {
                    if (i > 0 && temp[i].percentage < temp[i - 1].percentage) {
                        rank = i + 1;
                    }
                    printf("%d\t%d\t%-15s\t%.2f%%\t\t%c\n",
                           rank, temp[i].rollNumber, temp[i].name, temp[i].percentage, temp[i].grade);
                }
            }
        } else if (choice == 4) {
            if (count == 0) {
                printf("No student records to search.\n");
            } else {
                int mode;
                printf("1. Search by Roll Number\n2. Search by Name\nEnter choice: ");
                scanf("%d", &mode);

                found = 0;
                if (mode == 1) {
                    printf("Enter roll number: ");
                    scanf("%d", &roll);
                    for (i = 0; i < count; i++) {
                        if (s[i].rollNumber == roll) {
                            printf("\n--- Marksheet ---\n");
                            printf("Roll Number: %d\n", s[i].rollNumber);
                            printf("Name: %s\n", s[i].name);
                            printf("Marks: ");
                            for (j = 0; j < SUBJECTS; j++) {
                                printf("%d ", s[i].marks[j]);
                            }
                            printf("\nTotal: %d / %d\n", s[i].total, SUBJECTS * 100);
                            printf("Percentage: %.2f%%\n", s[i].percentage);
                            printf("Grade: %c\n", s[i].grade);
                            found = 1;
                        }
                    }
                } else if (mode == 2) {
                    printf("Enter name or part of name: ");
                    scanf(" %49[^\n]", query);
                    for (i = 0; i < count; i++) {
                        if (strstr(s[i].name, query) != NULL) {
                            printf("\n--- Marksheet ---\n");
                            printf("Roll Number: %d\n", s[i].rollNumber);
                            printf("Name: %s\n", s[i].name);
                            printf("Marks: ");
                            for (j = 0; j < SUBJECTS; j++) {
                                printf("%d ", s[i].marks[j]);
                            }
                            printf("\nTotal: %d / %d\n", s[i].total, SUBJECTS * 100);
                            printf("Percentage: %.2f%%\n", s[i].percentage);
                            printf("Grade: %c\n", s[i].grade);
                            found = 1;
                        }
                    }
                } else {
                    printf("Invalid choice.\n");
                    found = 1;
                }

                if (found == 0) {
                    printf("Student not found.\n");
                }
            }
        } else if (choice == 5) {
            printf("Exiting...\n");
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}
