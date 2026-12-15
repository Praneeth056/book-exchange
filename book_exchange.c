/*
 * Second-hand Book Exchange  (PPS Hackathon)
 * Functions:
 *   1) Add a book for sale (price + condition)
 *   2) Search by title or subject
 *   3) Mark a book as sold
 *   4) Show sellers with the most sales
 * Level up:
 *   5) Suggest books for a given semester
 */
#include <stdio.h>
#include <string.h>----
#include <ctype.h>

#define MAX 100

struct Book {
    int   id;
    char  title[50];
    char  subject[30];
    int   semester;
    float price;
    char  condition[15];
    char  seller[30];
    int   sold;            /* 0 = available, 1 = sold */
};

struct Book books[MAX];
int count = 0;

/* ---------- helper functions ---------- */

void toLower(char *s) {
    for (int i = 0; s[i] != '\0'; i++)
        s[i] = tolower((unsigned char)s[i]);
}

void printBook(struct Book b) {
    printf("ID:%d | %s | Subject: %s | Sem: %d | Rs.%.2f | %s | Seller: %s | %s\n",
           b.id, b.title, b.subject, b.semester, b.price,
           b.condition, b.seller, b.sold ? "SOLD" : "Available");
}

/* ---------- main features ---------- */

/* 1) List a book for sale */
void addBook(void) {
    if (count >= MAX) {
        printf("Book list is full!\n");
        return;
    }
    struct Book b;
    b.id = count + 1;

    printf("Title: ");
    scanf(" %[^\n]", b.title);
    printf("Subject: ");
    scanf(" %[^\n]", b.subject);
    printf("Semester (1-8): ");
    scanf("%d", &b.semester);
    printf("Price (Rs.): ");
    scanf("%f", &b.price);
    printf("Condition (Good/Fair/Poor): ");
    scanf(" %[^\n]", b.condition);
    printf("Seller name: ");
    scanf(" %[^\n]", b.seller);
    b.sold = 0;

    books[count++] = b;
    printf("Book added successfully! (ID = %d)\n", b.id);
}

/* View all books */
void viewAll(void) {
    if (count == 0) {
        printf("No books listed yet.\n");
        return;
    }
    for (int i = 0; i < count; i++)
        printBook(books[i]);
}

/* 2) Search by title or subject */
void searchBook(void) {
    char key[50], t[50], s[30];
    int found = 0;

    printf("Enter title or subject to search: ");
    scanf(" %[^\n]", key);
    toLower(key);

    for (int i = 0; i < count; i++) {
        strcpy(t, books[i].title);
        strcpy(s, books[i].subject);
        toLower(t);
        toLower(s);
        if (strstr(t, key) != NULL || strstr(s, key) != NULL) {
            printBook(books[i]);
            found = 1;
        }
    }
    if (!found)
        printf("No matching books found.\n");
}

/* 3) Mark a book as sold */
void markSold(void) {
    int id;
    printf("Enter book ID to mark as sold: ");
    scanf("%d", &id);

    if (id < 1 || id > count) {
        printf("Invalid ID.\n");
    } else if (books[id - 1].sold) {
        printf("This book is already sold.\n");
    } else {
        books[id - 1].sold = 1;
        printf("Book marked as sold.\n");
    }
}

/* 4) Show sellers with the most sales */
void topSellers(void) {
    char names[MAX][30];
    int  sales[MAX];
    int  n = 0;

    /* count sold books per seller */
    for (int i = 0; i < count; i++) {
        if (!books[i].sold) continue;
        int j;
        for (j = 0; j < n; j++) {
            if (strcmp(names[j], books[i].seller) == 0) {
                sales[j]++;
                break;
            }
        }
        if (j == n) {                       /* new seller */
            strcpy(names[n], books[i].seller);
            sales[n] = 1;
            n++;
        }
    }

    if (n == 0) {
        printf("No sales yet.\n");
        return;
    }

    /* sort highest to lowest (bubble sort) */
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (sales[j] < sales[j + 1]) {
                int  ts = sales[j];
                sales[j] = sales[j + 1];
                sales[j + 1] = ts;
                char tn[30];
                strcpy(tn, names[j]);
                strcpy(names[j], names[j + 1]);
                strcpy(names[j + 1], tn);
            }
        }
    }

    printf("--- Top Sellers ---\n");
    for (int i = 0; i < n; i++)
        printf("%d. %s - %d book(s) sold\n", i + 1, names[i], sales[i]);
}

/* 5) Level up: suggest books for a semester */
void suggestBooks(void) {
    int sem, found = 0;
    printf("Enter semester (1-8): ");
    scanf("%d", &sem);

    for (int i = 0; i < count; i++) {
        if (books[i].semester == sem && !books[i].sold) {
            printBook(books[i]);
            found = 1;
        }
    }
    if (!found)
        printf("No available books for semester %d.\n", sem);
}

/* ---------- main menu ---------- */

int main(void) {
    int choice;

    do {
        printf("\n===== Second-hand Book Exchange =====\n");
        printf("1. Add book for sale\n");
        printf("2. Search by title or subject\n");
        printf("3. Mark a book as sold\n");
        printf("4. Show top sellers\n");
        printf("5. Suggest books for a semester\n");
        printf("6. View all books\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {    /* handle wrong input */
            printf("Please enter a number.\n");
            while (getchar() != '\n');
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: addBook();      break;
            case 2: searchBook();   break;
            case 3: markSold();     break;
            case 4: topSellers();   break;
            case 5: suggestBooks(); break;
            case 6: viewAll();      break;
            case 0: printf("Thank you! Goodbye.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
