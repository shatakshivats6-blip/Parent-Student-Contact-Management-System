#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CONTACTS 400
#define FILENAME "contacts.txt"

struct Contact {
    int year; // 1 to 4
    char studentName[50];
    char parentContact[15];
    char parentEmail[50];
    char studentContact[15];
    char studentEmail[50];
};

void saveContacts(struct Contact contacts[], int n) {
    FILE *fp = fopen(FILENAME, "w");
    if (!fp) {
        printf("Error saving contacts!\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d|%s|%s|%s|%s|%s\n",
                contacts[i].year,
                contacts[i].studentName,
                contacts[i].parentContact,
                contacts[i].parentEmail,
                contacts[i].studentContact,
                contacts[i].studentEmail);
    }
    fclose(fp);
}

int loadContacts(struct Contact contacts[]) {
    FILE *fp = fopen(FILENAME, "r");
    int n = 0;
    if (!fp) return 0;
    while (!feof(fp)) {
        struct Contact c;
        int read = fscanf(fp, "%d|%49[^|]|%14[^|]|%49[^|]|%14[^|]|%49[^\n]\n",
            &c.year, c.studentName, c.parentContact, c.parentEmail, c.studentContact, c.studentEmail);
        if (read == 6) contacts[n++] = c;
    }
    fclose(fp);
    return n;
}

int main() {
    struct Contact contacts[MAX_CONTACTS];
    int n = 0, choice, i;
    char searchName[50];
    n = loadContacts(contacts);

    do {
        printf("\nContact Management Menu\n");
        printf("1. Add New Contact\n2. Search Contact\n3. View All Contacts\n4. Save & Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            int ch; while ((ch = getchar()) != EOF && ch != '\n') {}
            continue;
        }
        getchar(); // discard leftover newline
        switch (choice) {
        case 1:
            if (n >= MAX_CONTACTS) {
                printf("Address book full.\n");
                break;
            }
            printf("Enter Year (1-4): "); scanf("%d", &contacts[n].year); getchar();
            printf("Enter Student Name: "); fgets(contacts[n].studentName, 50, stdin);
            contacts[n].studentName[strcspn(contacts[n].studentName, "\n")] = '\0';
            printf("Enter Parent Contact Number: "); fgets(contacts[n].parentContact, 15, stdin);
            contacts[n].parentContact[strcspn(contacts[n].parentContact, "\n")] = '\0';
            printf("Enter Parent Email: "); fgets(contacts[n].parentEmail, 50, stdin);
            contacts[n].parentEmail[strcspn(contacts[n].parentEmail, "\n")] = '\0';
            printf("Enter Student Contact Number: "); fgets(contacts[n].studentContact, 15, stdin);
            contacts[n].studentContact[strcspn(contacts[n].studentContact, "\n")] = '\0';
            printf("Enter Student Email: "); fgets(contacts[n].studentEmail, 50, stdin);
            contacts[n].studentEmail[strcspn(contacts[n].studentEmail, "\n")] = '\0';
            n++;
            break;
        case 2:
            printf("Enter Student Name to search: ");
            fgets(searchName, 50, stdin);
            searchName[strcspn(searchName, "\n")] = '\0';
            for (i = 0; i < n; i++) {
                if (strcmp(contacts[i].studentName, searchName) == 0) {
                    printf("\nYear: %d\nStudent: %s\nParent Contact: %s\nParent Email: %s\nStudent Contact: %s\nStudent Email: %s\n",
                        contacts[i].year, contacts[i].studentName, contacts[i].parentContact,
                        contacts[i].parentEmail, contacts[i].studentContact, contacts[i].studentEmail);
                }
            }
            break;
        case 3:
            printf("\nAll Contacts:\n");
            for (i = 0; i < n; i++) {
                printf("Year: %d, Student: %s, Parent Contact: %s, Parent Email: %s, Student Contact: %s, Student Email: %s\n",
                    contacts[i].year, contacts[i].studentName, contacts[i].parentContact,
                    contacts[i].parentEmail, contacts[i].studentContact, contacts[i].studentEmail);
            }
            break;
        case 4:
            saveContacts(contacts, n);
            printf("Contacts saved to file. Goodbye!\n");
            break;
        default:
            printf("Invalid choice.\n");
            break;
        }
    } while (choice != 4);
    return 0;
}
