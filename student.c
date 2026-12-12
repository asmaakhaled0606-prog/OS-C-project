
#include <stdio.h>
#include "student.h"

float compute_average(const Student *s)
{
    float sum = 0;

    for (int i = 0; i < NUM_GRADES; i++)
    {
        sum += s->grades[i];
    }

    return sum / NUM_GRADES;
}

float read_grade(int number)
{
    float grade;

    printf("Enter grade %d: ", number);

    while (scanf("%f", &grade) != 1 || grade < 0 || grade > 100)
    {
        printf("Invalid grade! Enter a number between 0 and 100.\n");

        while (getchar() != '\n');

        printf("Enter grade %d again: ", number);
    }

    return grade;
}

void print_student(const Student *s)
{
    printf("ID: %d\n", s->id);
    printf("Name: %s\n", s->name);

    for (int i = 0; i < NUM_GRADES; i++)
    {
        printf("Grade %d: %.2f\n", i + 1, s->grades[i]);
    }

    printf("Average: %.2f\n", s->average);
}

void print_all(const Student *list, int count)
{
    if (count == 0)
    {
        printf("No students yet.\n");
        return;
    }

    for (const Student *p = list; p < list + count; p++)
    {
        print_student(p);
    }
}

Student *find_student(Student *list, int count, int id)
{
    for (int i = 0; i < count; i++)
    {
        if (list[i].id == id)
        {
            return &list[i];
        }
    }

    return NULL;
}

void swap_students(Student *a, Student *b)
{
    Student temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

void sort_by_average(Student *list, int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (list[j].average < list[j + 1].average)
            {
                swap_students(&list[j], &list[j + 1]);
            }
        }
    }
}

void update_grades(Student *s)
{
    for (int i = 0; i < NUM_GRADES; i++)
    {
        s->grades[i] = read_grade(i + 1);
    }

    s->average = compute_average(s);
}

int delete_student(Student *list, int *count, int id)
{
    Student *s = find_student(list, *count, id);

    if (s == NULL)
    {
        return 0;
    }

    for (Student *p = s; p < list + *count - 1; p++)
    {
        *p = *(p + 1);
    }

    (*count)--;

    return 1;
}

void print_stats(const Student *list, int count)
{
    if (count == 0)
    {
        printf("No students yet.\n");
        return;
    }

    float total = 0;
    int highest = 0;
    int lowest = 0;

    for (int i = 0; i < count; i++)
    {
        total += list[i].average;

        if (list[i].average > list[highest].average)
        {
            highest = i;
        }

        if (list[i].average < list[lowest].average)
        {
            lowest = i;
        }
    }

    printf("Class average: %.2f\n", total / count);
    printf("Highest average: %s (%.2f)\n",
           list[highest].name, list[highest].average);
    printf("Lowest average: %s (%.2f)\n",
           list[lowest].name, list[lowest].average);
}

void add_student(Student *list, int *count)
{
    if (*count >= MAX_STUDENTS)
    {
        printf("List is full!\n");
        return;
    }

    int id;

    printf("Enter student ID: ");
    scanf("%d", &id);

    if (find_student(list, *count, id) != NULL)
    {
        printf("ID already exists!\n");
        return;
    }

    Student *s = &list[*count];

    s->id = id;

    printf("Enter student name: ");
    scanf(" %49[^\n]", s->name);

    for (int i = 0; i < NUM_GRADES; i++)
    {
        s->grades[i] = read_grade(i + 1);
    }

    s->average = compute_average(s);

    (*count)++;

    printf("Student added successfully!\n");
}
