#include <stdio.h>
#include <string.h>

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phoneNumber[15];
    char email[50];
} Contact;

Contact contacts[MAX_CONTACTS];
int contactCount = 0;

void addContact() {
    if (contactCount >= MAX_CONTACTS) {
        printf("Danh b? ð? ð?y!\n");
        return;
    }
    Contact c;
    getchar(); 
    printf("Nh?p tên: ");
    fgets(c.name, sizeof(c.name), stdin);
    c.name[strcspn(c.name, "\n")] = '\0';

    printf("Nh?p s? ði?n tho?i: ");
    fgets(c.phoneNumber, sizeof(c.phoneNumber), stdin);
    c.phoneNumber[strcspn(c.phoneNumber, "\n")] = '\0';

    printf("Nh?p email: ");
    fgets(c.email, sizeof(c.email), stdin);
    c.email[strcspn(c.email, "\n")] = '\0';

    contacts[contactCount++] = c;
    printf("Ð? thêm liên h? thành công!\n");
}

void displayContacts() {
    if (contactCount == 0) {
        printf("Danh b? tr?ng.\n");
        return;
    }
    printf("\n--- Danh sách liên h? ---\n");
    for (int i = 0; i < contactCount; i++) {
        printf("Liên h? %d:\n", i + 1);
        printf("Tên: %s\n", contacts[i].name);
        printf("SÐT: %s\n", contacts[i].phoneNumber);
        printf("Email: %s\n", contacts[i].email);
        printf("-------------------------\n");
    }
}

void searchContact() {
    if (contactCount == 0) {
        printf("Danh b? tr?ng.\n");
        return;
    }
    char searchName[50];
    getchar();
    printf("Nh?p tên c?n t?m: ");
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < contactCount; i++) {
        if (strcmp(contacts[i].name, searchName) == 0) {
            printf("Ð? t?m th?y liên h?:\n");
            printf("Tên: %s\n", contacts[i].name);
            printf("SÐT: %s\n", contacts[i].phoneNumber);
            printf("Email: %s\n", contacts[i].email);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Không t?m th?y liên h? v?i tên '%s'.\n", searchName);
    }
}

void deleteContact() {
    if (contactCount == 0) {
        printf("Danh b? tr?ng.\n");
        return;
    }
    char deleteName[50];
    getchar();
    printf("Nh?p tên c?n xóa: ");
    fgets(deleteName, sizeof(deleteName), stdin);
    deleteName[strcspn(deleteName, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < contactCount; i++) {
        if (strcmp(contacts[i].name, deleteName) == 0) {
            for (int j = i; j < contactCount - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            contactCount--;
            printf("Ð? xóa liên h? '%s'.\n", deleteName);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Không t?m th?y liên h? v?i tên '%s'.\n", deleteName);
    }
}

int main() {
    int choice;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Thêm liên h? m?i\n");
        printf("2. Hi?n th? t?t c? liên h?\n");
        printf("3. T?m ki?m theo tên\n");
        printf("4. Xóa liên h? theo tên\n");
        printf("0. Thoát\n");
        printf("Ch?n: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addContact(); break;
            case 2: displayContacts(); break;
            case 3: searchContact(); break;
            case 4: deleteContact(); break;
            case 0: printf("Thoát chýõng tr?nh.\n"); break;
            default: printf("L?a ch?n không h?p l?!\n");
        }
    } while (choice != 0);

    return 0;
}
