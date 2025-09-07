#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void addBook();
void booksList();
void del();
void issueBook();
void issueList();
void returnBook();

struct books
{
    int id;
    char bookName[50];
    char authorName[50];
    char date[12];
} b;

struct student
{
    int bookId;
    char sName[50];
    char sClass[50];
    int sRoll;
    char bookName[50];
    char date[12];
} s;

FILE *fp;

int main()
{
    int ch;

    while (1)
    {
        system("cls");
        printf("<== Library Management System ==>\n");
        printf("1. Add Book\n");
        printf("2. Books List\n");
        printf("3. Remove Book\n");
        printf("4. Issue Book\n");
        printf("5. Issued Book List\n");
        printf("6. Return Book\n");
        printf("0. Exit\n\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);
        getchar();

        switch (ch)
        {
        case 0:
            exit(0);

        case 1:
            addBook();
            break;

        case 2:
            booksList();
            break;

        case 3:
            del();
            break;

        case 4:
            issueBook();
            break;

        case 5:
            issueList();
            break;

        case 6:
            returnBook();
            break;

        default:
            printf("Invalid Choice...\n\n");
        }

        printf("\nPress Enter to Continue...");
        getchar();
    }

    return 0;
}

void addBook()
{
    char myDate[12];
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(myDate, "%02d/%02d/%d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
    strcpy(b.date, myDate);

    fp = fopen("books.txt", "ab");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter book id: ");
    scanf("%d", &b.id);
    getchar();

    printf("Enter book name: ");
    fgets(b.bookName, sizeof(b.bookName), stdin);
    b.bookName[strcspn(b.bookName, "\n")] = '\0';

    printf("Enter author name: ");
    fgets(b.authorName, sizeof(b.authorName), stdin);
    b.authorName[strcspn(b.authorName, "\n")] = '\0';

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);

    printf("Book Added Successfully\n");
}

void booksList()
{
    system("cls");
    printf("<== Available Books ==>\n\n");
    printf("%-10s %-30s %-20s %s\n\n", "Book ID", "Book Name", "Author", "Date");

    fp = fopen("books.txt", "rb");
    if (fp == NULL)
    {
        printf("No books found.\n");
        return;
    }

    while (fread(&b, sizeof(b), 1, fp) == 1)
    {
        printf("%-10d %-30s %-20s %s\n", b.id, b.bookName, b.authorName, b.date);
    }

    fclose(fp);
}

void del()
{
    int id, f = 0;
    system("cls");
    printf("<== Remove Books ==>\n\n");
    printf("Enter Book id to remove: ");
    scanf("%d", &id);

    FILE *ft;

    fp = fopen("books.txt", "rb");
    if (fp == NULL)
    {
        printf("File not found.\n");
        return;
    }

    ft = fopen("temp.txt", "wb");

    while (fread(&b, sizeof(b), 1, fp) == 1)
    {
        if (id == b.id)
        {
            f = 1;
        }
        else
        {
            fwrite(&b, sizeof(b), 1, ft);
        }
    }

    fclose(fp);
    fclose(ft);

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (f == 1)
        printf("Deleted Successfully.\n");
    else
        printf("Record Not Found!\n");
}

void issueBook()
{
    char myDate[12];
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(myDate, "%02d/%02d/%d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
    strcpy(s.date, myDate);

    int f = 0;
    system("cls");
    printf("<== Issue Books ==>\n\n");
    printf("Enter Book id to issue: ");
    scanf("%d", &s.bookId);
    getchar();

    fp = fopen("books.txt", "rb");
    if (fp == NULL)
    {
        printf("No books available.\n");
        return;
    }

    while (fread(&b, sizeof(b), 1, fp) == 1)
    {
        if (b.id == s.bookId)
        {
            strcpy(s.bookName, b.bookName);
            f = 1;
            break;
        }
    }
    fclose(fp);

    if (f == 0)
    {
        printf("No book found with this id.\n");
        return;
    }

    FILE *check = fopen("issue.txt", "rb");
    if (check != NULL)
    {
        struct student temp;
        while (fread(&temp, sizeof(temp), 1, check) == 1)
        {
            if (temp.bookId == s.bookId)
            {
                printf("This book is already issued!\n");
                fclose(check);
                return;
            }
        }
        fclose(check);
    }

    printf("Enter Student Name: ");
    fgets(s.sName, sizeof(s.sName), stdin);
    s.sName[strcspn(s.sName, "\n")] = '\0';

    printf("Enter Student Class: ");
    fgets(s.sClass, sizeof(s.sClass), stdin);
    s.sClass[strcspn(s.sClass, "\n")] = '\0';

    printf("Enter Student Roll: ");
    scanf("%d", &s.sRoll);

    fp = fopen("issue.txt", "ab");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }
    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    FILE *ft = fopen("temp.txt", "wb");
    fp = fopen("books.txt", "rb");
    while (fread(&b, sizeof(b), 1, fp) == 1)
    {
        if (b.id != s.bookId)
            fwrite(&b, sizeof(b), 1, ft);
    }
    fclose(fp);
    fclose(ft);
    remove("books.txt");
    rename("temp.txt", "books.txt");

    printf("Book Issued Successfully\n");
}

void issueList()
{
    system("cls");
    printf("<== Book Issue List ==>\n\n");
    printf("%-10s %-30s %-20s %-10s %-30s %s\n\n",
           "BookID", "Student Name", "Class", "Roll", "Book Name", "Date");

    fp = fopen("issue.txt", "rb");
    if (fp == NULL)
    {
        printf("No issued books.\n");
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        printf("%-10d %-30s %-20s %-10d %-30s %s\n",
               s.bookId, s.sName, s.sClass, s.sRoll, s.bookName, s.date);
    }

    fclose(fp);
}

void returnBook()
{
    int id, roll, f = 0;
    system("cls");
    printf("<== Return Book ==>\n\n");
    printf("Enter Book ID to return: ");
    scanf("%d", &id);
    printf("Enter Student Roll: ");
    scanf("%d", &roll);

    FILE *ft;
    fp = fopen("issue.txt", "rb");
    if (fp == NULL)
    {
        printf("No issued books found.\n");
        return;
    }

    ft = fopen("temp.txt", "wb");

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.bookId == id && s.sRoll == roll)
        {
            f = 1;

            FILE *bfp = fopen("books.txt", "ab");
            if (bfp != NULL)
            {
                fwrite(&b, sizeof(b), 1, bfp);
                fclose(bfp);
            }
        }
        else
        {
            fwrite(&s, sizeof(s), 1, ft);
        }
    }

    fclose(fp);
    fclose(ft);

    remove("issue.txt");
    rename("temp.txt", "issue.txt");

    if (f == 1)
        printf("Book Returned Successfully.\n");
    else
        printf("Record Not Found!\n");
}