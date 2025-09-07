

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define CLEAR_SCREEN "cls"
#else
#define CLEAR_SCREEN "clear"
#endif


struct Book
{
    int id;
    char title[100];
    char author[100];
    int quantity;
};


void addBook();
void displayBooks();
void searchBook();
void issueBook();
void returnBook();
void deleteBook();


FILE *file;
// MAIN FUNCTION - Entry point of the program
int main()
{
    int choice;

    while (1)
    {
        system(CLEAR_SCREEN);
        printf("\n========== Library Management System ==========\n");
        printf("1. Add a New Book\n");
        printf("2. Display All Books\n");
        printf("3. Search for a Book\n");
        printf("4. Issue a Book\n");
        printf("5. Return a Book\n");
        printf("6. Delete a Book\n");
        printf("0. Exit\n");
        printf("=============================================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nError: Invalid input. Please enter a number.\n");
        
            while (getchar() != '\n')
                ;
            printf("Press Enter to continue...");
            getchar();
            continue;
        }

        switch (choice)
        {
        case 1:
            addBook();
            break;
        case 2:
            displayBooks();
            break;
        case 3:
            searchBook();
            break;
        case 4:
            issueBook();
            break;
        case 5:
            returnBook();
            break;
        case 6:
            deleteBook();
            break;
        case 0:
            printf("\nThank you for using the system. Goodbye! 👋\n");
            exit(0);
        default:
            printf("\nInvalid choice! Please try again.\n");
        }
        printf("\nPress Enter to continue...");
        
        while (getchar() != '\n')
            ;
        getchar();
    }

    return 0;
}

void addBook()
{
    struct Book newBook;
    system(CLEAR_SCREEN);
    printf("--- Add a New Book ---\n");

    printf("Enter Book ID: ");
    scanf("%d", &newBook.id);
    printf("Enter Book Title: ");
    scanf(" %[^\n]s", newBook.title); 
    printf("Enter Book Author: ");
    scanf(" %[^\n]s", newBook.author);
    printf("Enter Quantity: ");
    scanf("%d", &newBook.quantity);

    file = fopen("library.dat", "ab"); 
    if (file == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    fwrite(&newBook, sizeof(struct Book), 1, file);
    fclose(file);

    printf("\n✅ Book added successfully!\n");
}


void displayBooks()
{
    struct Book currentBook;
    system(CLEAR_SCREEN);
    printf("--- List of All Books ---\n");
    printf("%-10s %-30s %-20s %-10s\n", "ID", "Title", "Author", "Quantity");
    printf("----------------------------------------------------------------\n");

    file = fopen("library.dat", "rb"); 
    if (file == NULL)
    {
        printf("No books found or error opening file.\n");
        return;
    }

    while (fread(&currentBook, sizeof(struct Book), 1, file))
    {
        printf("%-10d %-30s %-20s %-10d\n", currentBook.id, currentBook.title, currentBook.author, currentBook.quantity);
    }

    fclose(file);
}


void searchBook()
{
    int searchId, found = 0;
    struct Book currentBook;
    system(CLEAR_SCREEN);
    printf("--- Search for a Book ---\n");
    printf("Enter Book ID to search for: ");
    scanf("%d", &searchId);

    file = fopen("library.dat", "rb");
    if (file == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    while (fread(&currentBook, sizeof(struct Book), 1, file))
    {
        if (currentBook.id == searchId)
        {
            printf("\n--- Book Found! ---\n");
            printf("ID: %d\nTitle: %s\nAuthor: %s\nQuantity: %d\n",
                   currentBook.id, currentBook.title, currentBook.author, currentBook.quantity);
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nBook with ID %d not found.\n", searchId);
    }

    fclose(file);
}

void issueBook()
{
    int issueId, found = 0;
    struct Book currentBook;
    system(CLEAR_SCREEN);
    printf("--- Issue a Book ---\n");
    printf("Enter Book ID to issue: ");
    scanf("%d", &issueId);

    file = fopen("library.dat", "rb+"); 
        if (file == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    while (fread(&currentBook, sizeof(struct Book), 1, file))
    {
        if (currentBook.id == issueId)
        {
            if (currentBook.quantity > 0)
            {
                currentBook.quantity--;
                fseek(file, -sizeof(struct Book), SEEK_CUR); 
                fwrite(&currentBook, sizeof(struct Book), 1, file);
                printf("\n✅ Book issued successfully!\n");
                printf("Remaining quantity: %d\n", currentBook.quantity);
            }
            else
            {
                printf("\nSorry, this book is out of stock.\n");
            }
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nBook with ID %d not found.\n", issueId);
    }

    fclose(file);
}

void returnBook()
{
    int returnId, found = 0;
    struct Book currentBook;
    system(CLEAR_SCREEN);
    printf("--- Return a Book ---\n");
    printf("Enter Book ID to return: ");
    scanf("%d", &returnId);

    file = fopen("library.dat", "rb+");
    if (file == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    while (fread(&currentBook, sizeof(struct Book), 1, file))
    {
        if (currentBook.id == returnId)
        {
            currentBook.quantity++;
            fseek(file, -sizeof(struct Book), SEEK_CUR);
            fwrite(&currentBook, sizeof(struct Book), 1, file);
            printf("\n✅ Book returned successfully!\n");
            printf("New quantity: %d\n", currentBook.quantity);
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nBook with ID %d not found.\n", returnId);
    }

    fclose(file);
}

void deleteBook()
{
    int deleteId, found = 0;
    struct Book currentBook;
    FILE *tempFile;

    system(CLEAR_SCREEN);
    printf("--- Delete a Book ---\n");
    printf("Enter Book ID to delete: ");
    scanf("%d", &deleteId);

    file = fopen("library.dat", "rb");
    tempFile = fopen("temp.dat", "wb");

    if (file == NULL || tempFile == NULL)
    {
        printf("Error opening file(s)!\n");
        return;
    }


    while (fread(&currentBook, sizeof(struct Book), 1, file))
    {
        if (currentBook.id != deleteId)
        {
            fwrite(&currentBook, sizeof(struct Book), 1, tempFile);
        }
        else
        {
            found = 1;
        }
    }

    fclose(file);
    fclose(tempFile);

    remove("library.dat");
    rename("temp.dat", "library.dat");

    if (found)
    {
        printf("\n✅ Book deleted successfully!\n");
    }
    else
    {
        printf("\nBook with ID %d not found.\n", deleteId);
    }
}
