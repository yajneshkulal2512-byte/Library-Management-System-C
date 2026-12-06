/*
 * Library Management System in C
 * Features: add, view, search, issue, return, delete books
 * Data is saved in a file (books.dat), so it stays after you close the program.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "books.dat"

typedef struct {
    int id;
    char title[50];
    char author[50];
    int issued;              /* 0 = available, 1 = issued */
    char issuedTo[30];
} Book;

/* ---------- helpers ---------- */
void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void readLine(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    fgets(buf, size, stdin);
    buf[strcspn(buf, "\n")] = '\0';
}

int idExists(int id) {
    FILE *fp = fopen(FILE_NAME, "rb");
    Book b;
    if (!fp) return 0;
    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        if (b.id == id) { fclose(fp); return 1; }
    }
    fclose(fp);
    return 0;
}

/* ---------- features ---------- */
void addBook(void) {
    Book b;
    FILE *fp;

    printf("Enter Book ID: ");
    if (scanf("%d", &b.id) != 1) { clearInput(); printf("Invalid ID.\n"); return; }
    clearInput();

    if (idExists(b.id)) { printf("A book with this ID already exists.\n"); return; }

    readLine("Enter Title: ", b.title, sizeof(b.title));
    readLine("Enter Author: ", b.author, sizeof(b.author));
    b.issued = 0;
    strcpy(b.issuedTo, "-");

    fp = fopen(FILE_NAME, "ab");
    if (!fp) { printf("Cannot open file.\n"); return; }
    fwrite(&b, sizeof(Book), 1, fp);
    fclose(fp);
    printf("Book added successfully.\n");
}

void displayBooks(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    Book b;
    int count = 0;

    if (!fp) { printf("No books found.\n"); return; }

    printf("\n%-6s %-25s %-20s %-10s %s\n", "ID", "Title", "Author", "Status", "Issued To");
    printf("---------------------------------------------------------------------------\n");
    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        printf("%-6d %-25s %-20s %-10s %s\n", b.id, b.title, b.author,
               b.issued ? "Issued" : "Available", b.issuedTo);
        count++;
    }
    fclose(fp);
    if (count == 0) printf("Library is empty.\n");
}

void searchBook(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    Book b;
    char key[50];
    int found = 0;

    if (!fp) { printf("No books found.\n"); return; }
    readLine("Enter title or author to search: ", key, sizeof(key));

    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        if (strstr(b.title, key) || strstr(b.author, key)) {
            printf("ID: %d | %s by %s | %s\n", b.id, b.title, b.author,
                   b.issued ? "Issued" : "Available");
            found = 1;
        }
    }
    fclose(fp);
    if (!found) printf("No matching book found.\n");
}

/* mode 1 = issue, mode 0 = return */
void issueOrReturn(int mode) {
    FILE *fp = fopen(FILE_NAME, "rb+");
    Book b;
    int id, found = 0;

    if (!fp) { printf("No books found.\n"); return; }
    printf("Enter Book ID: ");
    if (scanf("%d", &id) != 1) { clearInput(); fclose(fp); printf("Invalid ID.\n"); return; }
    clearInput();

    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        if (b.id == id) {
            found = 1;
            if (mode == 1 && b.issued) {
                printf("Book is already issued.\n");
            } else if (mode == 0 && !b.issued) {
                printf("Book was not issued.\n");
            } else {
                if (mode == 1) {
                    readLine("Issue to (student name): ", b.issuedTo, sizeof(b.issuedTo));
                    b.issued = 1;
                } else {
                    b.issued = 0;
                    strcpy(b.issuedTo, "-");
                }
                fseek(fp, -(long)sizeof(Book), SEEK_CUR);
                fwrite(&b, sizeof(Book), 1, fp);
                printf(mode == 1 ? "Book issued.\n" : "Book returned.\n");
            }
            break;
        }
    }
    fclose(fp);
    if (!found) printf("Book ID not found.\n");
}

void deleteBook(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *tmp;
    Book b;
    int id, found = 0;

    if (!fp) { printf("No books found.\n"); return; }
    printf("Enter Book ID to delete: ");
    if (scanf("%d", &id) != 1) { clearInput(); fclose(fp); printf("Invalid ID.\n"); return; }
    clearInput();

    tmp = fopen("temp.dat", "wb");
    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        if (b.id == id) found = 1;
        else fwrite(&b, sizeof(Book), 1, tmp);
    }
    fclose(fp);
    fclose(tmp);
    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);
    printf(found ? "Book deleted.\n" : "Book ID not found.\n");
}

/* ---------- main ---------- */
int main(void) {
    int choice;

    do {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n2. View All Books\n3. Search Book\n");
        printf("4. Issue Book\n5. Return Book\n6. Delete Book\n0. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { clearInput(); choice = -1; }
        else clearInput();

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: issueOrReturn(1); break;
            case 5: issueOrReturn(0); break;
            case 6: deleteBook(); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
