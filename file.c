#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// <-----------------------------------Structure For Book-------------------------------->
struct Book
{
    int book_id;
    char title[100];
    char author[50];
    char genre[30];
    int quantity;
    int available; // 1 -> True || 0 -> False
    struct Book *next;
};

// <----------------Book operations------------------>
// .......Create Book.......
struct Book *createBook(int id, char title[], char author[], char genre[], int qty)
{
    struct Book *newBook = (struct Book *)malloc(sizeof(struct Book));
    newBook->book_id = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    strcpy(newBook->genre, genre);
    newBook->quantity = qty;
    newBook->available = qty;
    newBook->next = NULL;
    return newBook;
}

// .....Add Book......
struct Book *addBook(struct Book *head)
{
    int id, qty;
    char title[100], author[50], genre[30];

    printf("=== Add New Book ===\n");
    printf("Enter Book Id: ");
    scanf("%d", &id);
    printf("Enter Book Title: ");
    scanf(" %[^\n]", title);
    printf("Enter Book Author: ");
    scanf(" %[^\n]", author);
    printf("Enter Book Genre: ");
    scanf(" %[^\n]", genre);
    printf("Enter Book Quantity: ");
    scanf("%d", &qty);

    struct Book *newBook = createBook(id, title, author, genre, qty);

    if (head == NULL)
    {
        printf("Book Added Successfully!\n\n");
        return newBook;
    }

    struct Book *temp = head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    temp->next = newBook;

    printf("Book Added Successfully!\n\n");
    return head;
}

//.........Function to display all the books........
void displayBook(struct Book *head)
{
    if (head == NULL)
    {
        printf("No Books to Display.\n\n");
        return;
    }

    printf("=== All Books ===\n");
    printf("ID\tTitle\t\tAuthor\t\tGenre\t\tQty\tAvailable\n");
    printf("----------------------------------------------------------------\n");

    struct Book *temp = head;
    while (temp != NULL)
    {
        printf("%d\t%s\t%s\t%s\t%d\t%d\n", temp->book_id, temp->title, temp->author, temp->genre,
               temp->quantity, temp->available);

        temp = temp->next;
    }
    printf("\n");
}

//.......Function to search book by ID......
struct Book *searchBook(struct Book *head, int id)
{
    struct Book *temp = head;
    while (temp != NULL)
    {
        if (temp->book_id == id)
        {
            return temp;
        }
        temp = temp->next;
    }
    return NULL; // Book not found.
}

// Alias for consistency
#define searchBookByID searchBook

//....Func to delete a Book by ID....
struct Book *deleteBook(struct Book *head, int id)
{
    if (head == NULL)
    {
        printf("No Books to Delete!\n\n");
        return NULL;
    }

    // if book is the head
    if (head->book_id == id)
    {
        struct Book *temp = head->next;
        printf("Deleting Book: %s\n", head->title);
        free(head);
        printf("Book Deleted Successfully!\n\n");
        return temp;
    }

    struct Book *curr = head;
    struct Book *prev = NULL;

    while (curr != NULL && curr->book_id != id)
    {
        prev = curr;
        curr = curr->next;
    }

    if (curr != NULL)
    {
        prev->next = curr->next;
        printf("Deleting Book: %s\n", curr->title);
        free(curr);
        printf("Book Deleted Successfully!\n\n");
    }
    else
    {
        printf("Book with ID %d not found.\n\n", id);
    }

    return head;
}

// <-----------------------------------Structure For Members-------------------------------->
struct Member
{
    int member_id;
    char name[100];
    char email[20];
    char phone[15];
    int books_issued;
    struct Member *next;
};

// <---------------Member Operations----------------->
//....Create Member.....
struct Member *createMember(int id, char name[], char email[], char phone[])
{
    struct Member *newMember = (struct Member *)malloc(sizeof(struct Member));
    newMember->member_id = id;
    strcpy(newMember->name, name);
    strcpy(newMember->email, email);
    strcpy(newMember->phone, phone);
    newMember->books_issued = 0;
    newMember->next = NULL;
    return newMember;
}

//....Function to add new Member....
struct Member *addMember(struct Member *head)
{
    int id;
    char name[100], email[20], phone[15];

    printf("=== Add New Member ===\n");
    printf("Enter Member ID: ");
    scanf("%d", &id);
    printf("Enter Name: ");
    scanf(" %[^\n]", name);
    printf("Enter Email: ");
    scanf("%s", email);
    printf("Enter Phone: ");
    scanf("%s", phone);

    struct Member *newMember = createMember(id, name, email, phone);

    if (head == NULL)
    {
        printf("New Member Added Successfully!\n\n");
        return newMember;
    }

    struct Member *temp = head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = newMember;

    printf("New Member Added Successfully!\n\n");
    return head;
}

//.....Func to display members.....
void displayMembers(struct Member *head)
{
    if (head == NULL)
    {
        printf("No Member Found!!\n\n");
        return;
    }

    printf("=== All Members ===\n");
    printf("ID\tName\t\tEmail\t\tPhone\t\tBooks Issued\n");
    printf("----------------------------------------------------------------\n");

    struct Member *temp = head;
    while (temp != NULL)
    {
        printf("%d\t%s\t%s\t%s\t%d\n", temp->member_id, temp->name, temp->email,
               temp->phone, temp->books_issued);
        temp = temp->next;
    }
    printf("\n");
}

//.....Func to search member by ID.....
struct Member *searchMember(struct Member *head, int id)
{
    struct Member *temp = head;
    while (temp != NULL)
    {
        if (temp->member_id == id)
        {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

// Alias for consistency
#define searchMemberByID searchMember

//....Func to delete a Member by ID....
struct Member *deleteMember(struct Member *head, int id)
{
    if (head == NULL)
    {
        printf("No Members to Delete!\n\n");
        return NULL;
    }

    // Member is at head
    if (head->member_id == id)
    {
        struct Member *temp = head->next;
        printf("Deleting Member: %s\n", head->name);
        free(head);
        printf("Member Deleted Successfully!!\n\n");
        return temp;
    }

    struct Member *curr = head;
    struct Member *prev = NULL;

    while (curr != NULL && curr->member_id != id)
    {
        prev = curr;
        curr = curr->next;
    }

    if (curr != NULL)
    {
        prev->next = curr->next;
        printf("Deleting Member: %s\n", curr->name);
        free(curr);
        printf("Member Deleted Successfully!!\n\n");
    }
    else
    {
        printf("Member Not Found!!!\n\n");
    }
    return head;
}

// <---------------------------File Handling For Books---------------------------->
//.....Func to save books.....
void saveBooksToFile(struct Book *head)
{
    FILE *file = fopen("books.txt", "w");
    if (file == NULL)
    {
        printf("Error Opening File!!\n");
        return;
    }

    struct Book *temp = head;
    while (temp != NULL)
    {
        fprintf(file, "%d|%s|%s|%s|%d|%d\n", temp->book_id, temp->title, temp->author, temp->genre,
                temp->quantity, temp->available);
        temp = temp->next;
    }

    fclose(file);
    printf("Books Saved Successfully!\n\n");
}

//.....Func to load books.....
struct Book *loadBooksFromFile()
{
    FILE *file = fopen("books.txt", "r");
    if (file == NULL)
    {
        printf("No Book Found!!\n");
        return NULL;
    }

    struct Book *head = NULL;
    struct Book *tail = NULL;

    char line[500];
    while (fgets(line, sizeof(line), file))
    {
        line[strcspn(line, "\n")] = 0;

        int id, qty, available;
        char title[100], author[50], genre[30];

        char *token = strtok(line, "|");
        if (token == NULL)
            continue;
        id = atoi(token);

        token = strtok(NULL, "|");
        if (token == NULL)
            continue;
        strcpy(title, token);

        token = strtok(NULL, "|");
        if (token == NULL)
            continue;
        strcpy(author, token);

        token = strtok(NULL, "|");
        if (token == NULL)
            continue;
        strcpy(genre, token);

        token = strtok(NULL, "|");
        if (token == NULL)
            continue;
        qty = atoi(token);

        token = strtok(NULL, "|");
        if (token == NULL)
            continue;
        available = atoi(token);

        // Create New Book Node
        struct Book *newBook = createBook(id, title, author, genre, qty);
        newBook->available = available;

        if (head == NULL)
        {
            head = newBook;
            tail = newBook;
        }
        else
        {
            tail->next = newBook;
            tail = newBook;
        }
    }

    fclose(file);
    printf("Books Loaded From file Successfully!!\n\n");
    return head;
}

// <---------------------------File Handling For Members---------------------------->
//....Func to save Members to File....
void saveMembersToFile(struct Member *head)
{
    FILE *file = fopen("members.txt", "w");
    if (file == NULL)
    {
        printf("Error Opening File!!\n");
        return;
    }

    struct Member *temp = head;
    while (temp != NULL)
    {
        fprintf(file, "%d|%s|%s|%s|%d\n", temp->member_id, temp->name, temp->email,
                temp->phone, temp->books_issued);
        temp = temp->next;
    }

    fclose(file);
    printf("Added Members Successfully To the File!!\n\n");
}

//....Func to load members from file....
struct Member *loadMembersFromFile()
{
    FILE *file = fopen("members.txt", "r");
    if (file == NULL)
    {
        printf("No Members Found!!\n");
        return NULL;
    }

    struct Member *head = NULL;
    struct Member *tail = NULL;

    char line[500];
    while (fgets(line, sizeof(line), file))
    {
        line[strcspn(line, "\n")] = 0;

        int id, books_issued;
        char name[100], email[50], phone[15];

        char *token = strtok(line, "|");
        if (token == NULL)
            continue;
        id = atoi(token);

        token = strtok(NULL, "|");
        if (token == NULL)
            continue;
        strcpy(name, token);

        token = strtok(NULL, "|");
        if (token == NULL)
            continue;
        strcpy(email, token);

        token = strtok(NULL, "|");
        if (token == NULL)
            continue;
        strcpy(phone, token);

        token = strtok(NULL, "|");
        if (token == NULL)
            continue;
        books_issued = atoi(token);

        // Create new Member node
        struct Member *newMember = createMember(id, name, email, phone);
        newMember->books_issued = books_issued;

        if (head == NULL)
        {
            head = newMember;
            tail = newMember;
        }
        else
        {
            tail->next = newMember;
            tail = newMember;
        }
    }

    fclose(file);
    printf("Members Loaded From File Successfully!\n\n");
    return head;
}

// <---------------------Transaction System-------------------------------->

struct Transaction
{
    int book_id;
    int member_id;
    struct Transaction *next;
};

// Func to issue a book
void issueBook(struct Book *bookHead, struct Member *memberHead, struct Transaction **transHead)
{
    int book_id, member_id;

    printf("\n=== ISSUE BOOK ===\n");
    printf("Enter Book ID: ");
    scanf("%d", &book_id);
    printf("Enter Member ID: ");
    scanf("%d", &member_id);

    // Find the book
    struct Book *book = searchBookByID(bookHead, book_id);
    if (book == NULL)
    {
        printf("Book not found!\n\n");
        return;
    }

    if (book->available <= 0)
    {
        printf("Book not available!\n\n");
        return;
    }

    // Find the member
    struct Member *member = searchMemberByID(memberHead, member_id);
    if (member == NULL)
    {
        printf("Member not found!\n\n");
        return;
    }

    // Create simple transaction
    struct Transaction *newTrans = (struct Transaction *)malloc(sizeof(struct Transaction));
    newTrans->book_id = book_id;
    newTrans->member_id = member_id;
    newTrans->next = *transHead;
    *transHead = newTrans;

    book->available--;
    member->books_issued++;

    printf("Book issued successfully!\n\n");
}

// Func to return a book
void returnBook(struct Book *bookHead, struct Member *memberHead, struct Transaction **transHead)
{
    int book_id, member_id;

    printf("\n=== RETURN BOOK ===\n");
    printf("Enter Book ID: ");
    scanf("%d", &book_id);
    printf("Enter Member ID: ");
    scanf("%d", &member_id);

    // Find the transaction
    struct Transaction *current = *transHead;
    struct Transaction *prev = NULL;

    while (current != NULL)
    {
        if (current->book_id == book_id && current->member_id == member_id)
        {
            if (prev == NULL)
            {
                *transHead = current->next;
            }
            else
            {
                prev->next = current->next;
            }

            // Update book and member
            struct Book *book = searchBookByID(bookHead, book_id);
            struct Member *member = searchMemberByID(memberHead, member_id);

            if (book != NULL)
                book->available++;
            if (member != NULL)
                member->books_issued--;

            free(current);
            printf("Book returned successfully!\n\n");
            return;
        }
        prev = current;
        current = current->next;
    }

    printf("No matching transaction found!\n\n");
}

void displayTransactions(struct Transaction *transHead, struct Book *bookHead, struct Member *memberHead)
{
    if (transHead == NULL)
    {
        printf("No active transactions!\n\n");
        return;
    }

    printf("\n=== ACTIVE TRANSACTIONS ===\n");
    struct Transaction *temp = transHead;
    while (temp != NULL)
    {
        struct Book *book = searchBookByID(bookHead, temp->book_id);
        struct Member *member = searchMemberByID(memberHead, temp->member_id);

        if (book != NULL && member != NULL)
        {
            printf("Book: %s (ID: %d) -> Member: %s (ID: %d)\n",
                   book->title, book->book_id, member->name, member->member_id);
        }
        temp = temp->next;
    }
    printf("\n");
}

//<----------------------------------Sorting Books / Members Alogs--------------------------->

// Bubble sort for books by title

void sortBooksByTitle(struct Book *head)
{
    if (head == NULL)
    {
        printf("No books to sort!\n\n");
        return;
    }

    int swapped;
    struct Book *ptr1;
    struct Book *lptr = NULL;

    do
    {
        swapped = 0;
        ptr1 = head;

        while (ptr1->next != lptr)
        {
            if (strcmp(ptr1->title, ptr1->next->title) > 0)
            {
                int temp_id = ptr1->book_id;
                char temp_title[100], temp_author[50], temp_genre[30];
                int temp_qty = ptr1->quantity;
                int temp_avail = ptr1->available;

                strcpy(temp_title, ptr1->title);
                strcpy(temp_author, ptr1->author);
                strcpy(temp_genre, ptr1->genre);

                ptr1->book_id = ptr1->next->book_id;
                strcpy(ptr1->title, ptr1->next->title);
                strcpy(ptr1->author, ptr1->next->author);
                strcpy(ptr1->genre, ptr1->next->genre);
                ptr1->quantity = ptr1->next->quantity;
                ptr1->available = ptr1->next->available;

                ptr1->next->book_id = temp_id;
                strcpy(ptr1->next->title, temp_title);
                strcpy(ptr1->next->author, temp_author);
                strcpy(ptr1->next->genre, temp_genre);
                ptr1->next->quantity = temp_qty;
                ptr1->next->available = temp_avail;

                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("Books sorted by title successfully!\n\n");
}

// Bubble sort for members by name

void sortMembersByName(struct Member *head)
{
    if (head == NULL)
    {
        printf("No members to sort!\n\n");
        return;
    }

    int swapped;
    struct Member *ptr1;
    struct Member *lptr = NULL;

    do
    {
        swapped = 0;
        ptr1 = head;

        while (ptr1->next != lptr)
        {
            if (strcmp(ptr1->name, ptr1->next->name) > 0)
            {
                int temp_id = ptr1->member_id;
                char temp_name[100], temp_email[20], temp_phone[15];
                int temp_issued = ptr1->books_issued;

                strcpy(temp_name, ptr1->name);
                strcpy(temp_email, ptr1->email);
                strcpy(temp_phone, ptr1->phone);

                ptr1->member_id = ptr1->next->member_id;
                strcpy(ptr1->name, ptr1->next->name);
                strcpy(ptr1->email, ptr1->next->email);
                strcpy(ptr1->phone, ptr1->next->phone);
                ptr1->books_issued = ptr1->next->books_issued;

                ptr1->next->member_id = temp_id;
                strcpy(ptr1->next->name, temp_name);
                strcpy(ptr1->next->email, temp_email);
                strcpy(ptr1->next->phone, temp_phone);
                ptr1->next->books_issued = temp_issued;

                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("Members sorted by name successfully!\n\n");
}

// <----------------------- Menu Options---------------------------->

void bookManagementMenu(struct Book **bookHead)
{
    int choice, id;

    do
    {
        printf("\n=== BOOK MANAGEMENT ===\n");
        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book by ID\n");
        printf("4. Delete Book\n");
        printf("5. Sort Books by Title\n");
        // printf("6. Save Books to File\n");
        printf("7. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            *bookHead = addBook(*bookHead);
            break;
        case 2:
            displayBook(*bookHead);
            break;
        case 3:
        {
            printf("Enter Book ID to search: ");
            scanf("%d", &id);
            struct Book *foundBook = searchBookByID(*bookHead, id);
            if (foundBook != NULL)
            {
                printf("Book Found: %s by %s (Available: %d/%d)\n\n",
                       foundBook->title, foundBook->author,
                       foundBook->available, foundBook->quantity);
            }
            else
            {
                printf("Book not found!\n\n");
            }
            break;
        }
        case 4:
            printf("Enter Book ID to delete: ");
            scanf("%d", &id);
            *bookHead = deleteBook(*bookHead, id);
            break;
        case 5:
            sortBooksByTitle(*bookHead);
            break;
        case 6:
            saveBooksToFile(*bookHead);
            break;
        case 7:
            printf("Returning to main menu...\n\n");
            break;
        default:
            printf("Invalid choice! Try again.\n\n");
        }
    } while (choice != 7);
}

void memberManagementMenu(struct Member **memberHead)
{
    int choice, id;

    do
    {
        printf("\n=== MEMBER MANAGEMENT ===\n");
        printf("1. Add Member\n");
        printf("2. Display All Members\n");
        printf("3. Search Member by ID\n");
        printf("4. Delete Member\n");
        printf("5. Sort Members by Name\n");
        // printf("6. Save Members to File\n");
        printf("7. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            *memberHead = addMember(*memberHead);
            break;
        case 2:
            displayMembers(*memberHead);
            break;
        case 3:
        {
            printf("Enter Member ID to search: ");
            scanf("%d", &id);
            struct Member *foundMember = searchMemberByID(*memberHead, id);
            if (foundMember != NULL)
            {
                printf("Member Found: %s (%s)\n\n", foundMember->name, foundMember->email);
            }
            else
            {
                printf("Member not found!\n\n");
            }
            break;
        }
        case 4:
            printf("Enter Member ID to delete: ");
            scanf("%d", &id);
            *memberHead = deleteMember(*memberHead, id);
            break;
        case 5:
            sortMembersByName(*memberHead);
            break;
        case 6:
            saveMembersToFile(*memberHead);
            break;
        case 7:
            printf("Returning to main menu...\n\n");
            break;
        default:
            printf("Invalid choice! Try again.\n\n");
        }
    } while (choice != 7);
}

void displayMainMenu()
{
    printf("\n=== LIBRARY MANAGEMENT SYSTEM ===\n");
    printf("1. Book Management\n");
    printf("2. Member Management\n");
    printf("3. Issue Book\n");
    printf("4. Return Book\n");
    printf("5. View Transactions\n");
    printf("6. Display All Data\n");
    // printf("7. Show Popular Books Report\n");
    printf("8. Exit\n");
    printf("Enter your choice: ");
}

// <-------------- Main Function----------------->

int main()
{
    struct Book *bookHead = loadBooksFromFile();
    struct Member *memberHead = loadMembersFromFile();
    struct Transaction *transHead = NULL;

    int choice;

    do
    {
        displayMainMenu();
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            bookManagementMenu(&bookHead);
            break;
        case 2:
            memberManagementMenu(&memberHead);
            break;
        case 3:
            issueBook(bookHead, memberHead, &transHead);
            break;
        case 4:
            returnBook(bookHead, memberHead, &transHead);
            break;
        case 5:
            displayTransactions(transHead, bookHead, memberHead);
            break;
        case 6:
            printf("\n=== ALL BOOKS ===\n");
            displayBook(bookHead);
            printf("\n=== ALL MEMBERS ===\n");
            displayMembers(memberHead);
            break;
        // case 7:
        //     printf("\nPopular Books Report feature not implemented yet.\n\n");
        //     break;
        case 8:
            printf("\nSaving data and exiting...\n");
            saveBooksToFile(bookHead);
            saveMembersToFile(memberHead);
            break;
        default:
            printf("Invalid choice! Please try again.\n\n");
        }
    } while (choice != 8);

    return 0;
}
