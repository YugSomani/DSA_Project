#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Contact {
    char name[50];
    char phone[20];
    char email[50];
    char address[100];
    struct Contact* next;
};

struct Contact* head = NULL;
struct Contact* backup = NULL;

void copy_string(char to[], char from[]) {
    strcpy(to, from);
}

struct Contact* copy_list(struct Contact* source) {
    struct Contact* new_head = NULL;
    struct Contact* tail = NULL;
    while (source != NULL) {
        struct Contact* temp = (struct Contact*)malloc(sizeof(struct Contact));
        copy_string(temp->name, source->name);
        copy_string(temp->phone, source->phone);
        copy_string(temp->email, source->email);
        copy_string(temp->address, source->address);
        temp->next = NULL;

        if (new_head == NULL) {
            new_head = temp;
            tail = temp;
        } else {
            tail->next = temp;
            tail = temp;
        }
        source = source->next;
    }
    return new_head;
}

void save_to_file() {
    FILE* file = fopen("phonebook.txt", "w");
    struct Contact* temp = head;
    while (temp != NULL) {
        fprintf(file, "%s|%s|%s|%s\n", temp->name, temp->phone, temp->email, temp->address);
        temp = temp->next;
    }
    fclose(file);
}

void load_from_file() {
    FILE* file = fopen("phonebook.txt", "r");
    if (file == NULL) return;

    struct Contact* last = NULL;
    char name[50], phone[20], email[50], address[100];

    while (fscanf(file, "%[^|]|%[^|]|%[^|]|%[^\n]\n", name, phone, email, address) == 4) {
        struct Contact* temp = (struct Contact*)malloc(sizeof(struct Contact));
        copy_string(temp->name, name);
        copy_string(temp->phone, phone);
        copy_string(temp->email, email);
        copy_string(temp->address, address);
        temp->next = NULL;

        if (head == NULL) {
            head = temp;
            last = temp;
        } else {
            last->next = temp;
            last = temp;
        }
    }
    fclose(file);
}

void add_contact() {
    backup = copy_list(head);  

    struct Contact* new_contact = (struct Contact*)malloc(sizeof(struct Contact));
    printf("Enter name: ");
    fgets(new_contact->name, 50, stdin);
    printf("Enter phone: ");
    fgets(new_contact->phone, 20, stdin);
    printf("Enter email: ");
    fgets(new_contact->email, 50, stdin);
    printf("Enter address: ");
    fgets(new_contact->address, 100, stdin);

    new_contact->name[strcspn(new_contact->name, "\n")] = 0;
    new_contact->phone[strcspn(new_contact->phone, "\n")] = 0;
    new_contact->email[strcspn(new_contact->email, "\n")] = 0;
    new_contact->address[strcspn(new_contact->address, "\n")] = 0;

    new_contact->next = head;
    head = new_contact;

    save_to_file();  
    printf("Contact added and saved.\n");
}

void show_contacts() {
    if (head == NULL) {
        printf("No contacts found.\n");
        return;
    }
    struct Contact* temp = head;
    while (temp != NULL) {
        printf("\nName: %s\nPhone: %s\nEmail: %s\nAddress: %s\n", temp->name, temp->phone, temp->email, temp->address);
        temp = temp->next;
    }
}

void search_contact() {
    char search[50];
    printf("Enter name to search: ");
    fgets(search, 50, stdin);
    search[strcspn(search, "\n")] = 0;

    struct Contact* temp = head;
    int found = 0;
    while (temp != NULL) {
        if (strcmp(temp->name, search) == 0) {
            printf("\nFound:\nPhone: %s\nEmail: %s\nAddress: %s\n", temp->phone, temp->email, temp->address);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found) {
        printf("Contact not found.\n");
    }
}

void undo() {
    struct Contact* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
    head = copy_list(backup);
    save_to_file();
    printf("Undo successful.\n");
}

int main() {
    int choice;
    char flush;

    load_from_file();  

    do {
        printf("\n=== Phonebook Menu ===\n");
        printf("1. Add Contact\n2. Show Contacts\n3. Search Contact\n4. Undo Last Change\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        while ((flush = getchar()) != '\n' && flush != EOF);

        if (choice == 1) add_contact();
        else if (choice == 2) show_contacts();
        else if (choice == 3) search_contact();
        else if (choice == 4) undo();
        else if (choice == 5) printf("Exiting...\n");
        else printf("Invalid choice.\n");

    } while (choice != 5);

    return 0;
}