#include <stdio.h>
#include <string.h>

// Structure for storing book information
struct Book
{
    int id;
    char name[50];
    char author[50];
    float price;
    int isAvailable;
};

// Global array and variable
struct Book books[100];
int totalBooks = 0;

// Function to find a book by ID
int findBook(int id)
{
    for (int i = 0; i < totalBooks; i++)
    {
        if (books[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

// Function to add a new book
void addBook()
{
    int id;

    printf("\n========== ADD NEW BOOK ==========\n");

    if (totalBooks >= 100)
    {
        printf("Library storage is full!\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d", &id);

    if (findBook(id) != -1)
    {
        printf("\nThis Book ID already exists!\n");
        return;
    }

    books[totalBooks].id = id;

    printf("Enter Book Name: ");
    scanf(" %49[^\n]", books[totalBooks].name);

    printf("Enter Author Name: ");
    scanf(" %49[^\n]", books[totalBooks].author);

    printf("Enter Book Price: ");
    scanf("%f", &books[totalBooks].price);

    books[totalBooks].isAvailable = 1;

    totalBooks++;

    printf("\n[ SUCCESS ] Book Added Successfully!\n");
}

// Function to display all books
void displayBooks()
{
    printf("\n================ ALL BOOKS ================\n");

    if (totalBooks == 0)
    {
        printf("No books found in the library!\n");
        return;
    }

    printf("%-8s %-24s %-20s %-10s %-12s\n",
           "ID", "BOOK NAME", "AUTHOR", "PRICE", "STATUS");

    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < totalBooks; i++)
    {
        printf("%-8d %-24.24s %-20.20s %-10.2f %-12s\n",
               books[i].id,
               books[i].name,
               books[i].author,
               books[i].price,
               books[i].isAvailable ? "Available" : "Borrowed");
    }

    printf("--------------------------------------------------------------------------\n");
}

// Function to search a book
void searchBook()
{
    int id, index;

    printf("\n========== SEARCH BOOK ==========\n");
    printf("Enter Book ID: ");
    scanf("%d", &id);

    index = findBook(id);

    if (index != -1)
    {
        printf("\nBook Found!\n");
        printf("Book ID   : %d\n", books[index].id);
        printf("Book Name : %s\n", books[index].name);
        printf("Author    : %s\n", books[index].author);
        printf("Price     : %.2f\n", books[index].price);

        if (books[index].isAvailable == 1)
            printf("Status    : Available\n");
        else
            printf("Status    : Borrowed\n");
    }
    else
    {
        printf("\nBook Not Found!\n");
    }
}

// Function to borrow a book
void borrowBook()
{
    int id, index;

    printf("\n========== BORROW BOOK ==========\n");
    printf("Enter Book ID: ");
    scanf("%d", &id);

    index = findBook(id);

    if (index == -1)
    {
        printf("\nBook Not Found!\n");
    }
    else if (books[index].isAvailable == 1)
    {
        books[index].isAvailable = 0;
        printf("\nBook Borrowed Successfully!\n");
    }
    else
    {
        printf("\nSorry! This Book Is Already Borrowed.\n");
    }
}

// Function to return a book
void returnBook()
{
    int id, index;

    printf("\n========== RETURN BOOK ==========\n");
    printf("Enter Book ID: ");
    scanf("%d", &id);

    index = findBook(id);

    if (index == -1)
    {
        printf("\nBook Not Found!\n");
    }
    else if (books[index].isAvailable == 0)
    {
        books[index].isAvailable = 1;
        printf("\nBook Returned Successfully!\n");
    }
    else
    {
        printf("\nThis Book Was Not Borrowed!\n");
    }
}

// Function to show available books
void availableBooks()
{
    int found = 0;

    printf("\n========== AVAILABLE BOOKS ==========\n");

    for (int i = 0; i < totalBooks; i++)
    {
        if (books[i].isAvailable == 1)
        {
            printf("\nID: %d", books[i].id);
            printf("\nName: %s", books[i].name);
            printf("\nAuthor: %s\n", books[i].author);

            found = 1;
        }
    }

    if (found == 0)
    {
        printf("\nNo Available Books!\n");
    }
}

// Function to show library statistics
void libraryStatistics()
{
    int available = 0;
    int borrowed = 0;

    for (int i = 0; i < totalBooks; i++)
    {
        if (books[i].isAvailable == 1)
            available++;
        else
            borrowed++;
    }

    printf("\n========== LIBRARY STATISTICS ==========\n");
    printf("Total Books     : %d\n", totalBooks);
    printf("Available Books : %d\n", available);
    printf("Borrowed Books  : %d\n", borrowed);
}

// Main function
int main()
{
    int choice;

    do
    {
        printf("\n\n");
        printf("============================================\n");
        printf("       MINI LIBRARY MANAGEMENT SYSTEM\n");
        printf("============================================\n");

        printf("       Welcome to Our Library!\n\n");

        printf("  1. Add New Book\n");
        printf("  2. Display All Books\n");
        printf("  3. Search Book\n");
        printf("  4. Borrow Book\n");
        printf("  5. Return Book\n");
        printf("  6. Available Books\n");
        printf("  7. Library Statistics\n");
        printf("  8. Exit\n");

        printf("--------------------------------------------\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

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
                borrowBook();
                break;

            case 5:
                returnBook();
                break;

            case 6:
                availableBooks();
                break;

            case 7:
                libraryStatistics();
                break;

            case 8:
                printf("\nThank You for Using Our Library System!\n");
                printf("Have a Nice Day!\n");
                break;

            default:
                printf("\nInvalid Choice! Please Try Again.\n");
        }

    } while (choice != 8);

    return 0;
    }
