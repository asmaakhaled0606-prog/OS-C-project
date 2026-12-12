
#include <stdio.h>
#include "student.h"

int main(void)
{
    Student students[MAX_STUDENTS];

    int count = 0;
    int choice;
    int id;

    Student *s;

    do
    {
        printf("\n===== Student Manager =====\n");
        printf("1. Add student\n");
        printf("2. Show all students\n");
        printf("3. Find student by ID\n");
        printf("4. Sort by average\n");
        printf("5. Update grades\n");
        printf("6. Delete student\n");
        printf("7. Class statistics\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                add_student(students, &count);
                break;

            case 2:
                print_all(students, count);
                break;

            case 3:
                printf("Enter student ID: ");
                scanf("%d", &id);

                s = find_student(students, count, id);

                if (s != NULL)
                    print_student(s);
                else
                    printf("Not found.\n");

                break;

            case 4:
                sort_by_average(students, count);
                print_all(students, count);
                break;

            case 5:
                printf("Enter student ID: ");
                scanf("%d", &id);

                s = find_student(students, count, id);

                if (s != NULL)
                {
                    update_grades(s);
                    printf("Grades updated.\n");
                }
                else
                    printf("Not found.\n");

                break;

            case 6:
                printf("Enter student ID: ");
                scanf("%d", &id);

                if (delete_student(students, &count, id))
                    printf("Student deleted.\n");
                else
                    printf("Not found.\n");

                break;

            case 7:
                print_stats(students, count);
                break;

            case 0:
                printf("Bye!\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);

    return 0;
}

