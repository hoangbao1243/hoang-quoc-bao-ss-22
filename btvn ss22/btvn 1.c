#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100

typedef struct {
    char name[50];
    int age;
    float grade;
} Student;

Student students[MAX_STUDENTS];
int studentCount = 0;

void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("Danh sách ð? ð?y!\n");
        return;
    }
    Student s;
    printf("Nh?p tên h?c sinh: ");
    getchar(); 
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0'; 

    printf("Nh?p tu?i: ");
    scanf("%d", &s.age);

    printf("Nh?p ði?m: ");
    scanf("%f", &s.grade);

    students[studentCount++] = s;
    printf("Ð? thêm h?c sinh thành công!\n");
}

void displayStudents() {
    if (studentCount == 0) {
        printf("Chýa có h?c sinh nào.\n");
        return;
    }
    printf("\n--- Danh sách h?c sinh ---\n");
    for (int i = 0; i < studentCount; i++) {
        printf("H?c sinh %d:\n", i + 1);
        printf("Tên: %s\n", students[i].name);
        printf("Tu?i: %d\n", students[i].age);
        printf("Ði?m: %.2f\n", students[i].grade);
        printf("-------------------------\n");
    }
}

void averageGrade() {
    if (studentCount == 0) {
        printf("Chýa có h?c sinh ð? tính ði?m trung b?nh.\n");
        return;
    }
    float sum = 0;
    for (int i = 0; i < studentCount; i++) {
        sum += students[i].grade;
    }
    printf("Ði?m trung b?nh c?a t?t c? h?c sinh: %.2f\n", sum / studentCount);
}

int main() {
    int choice;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Nh?p thông tin h?c sinh\n");
        printf("2. Hi?n th? thông tin h?c sinh\n");
        printf("3. Tính ði?m trung b?nh\n");
        printf("0. Thoát\n");
        printf("Ch?n: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: averageGrade(); break;
            case 0: printf("Thoát chýõng tr?nh.\n"); break;
            default: printf("L?a ch?n không h?p l?!\n");
        }
    } while (choice != 0);

    return 0;
}vv 
