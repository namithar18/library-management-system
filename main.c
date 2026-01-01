#include "library.h"

void displayMenu()
{
    printf("\n========================================\n");
    printf("   LIBRARY MANAGEMENT SYSTEM\n");
    printf("========================================\n");
    printf("1.  Add Book\n");
    printf("2.  Delete Book\n");
    printf("3.  Search Book\n");
    printf("4.  Display All Books\n");
    printf("5.  Add User\n");
    printf("6.  Delete User\n");
    printf("7.  Search User\n");
    printf("8.  Display All Users\n");
    printf("9.  Borrow Book (Issue)\n");
    printf("10. Return Book\n");
    printf("11. Renew Book\n");
    printf("12. Display Overdue Books\n");
    printf("13. Add to Waiting Queue\n");
    printf("14. Display Waiting Queue\n");
    printf("15. View Borrowing History\n");
    printf("16. Get Book Recommendations\n");
    printf("17. Display Transaction History\n");
    printf("18. Exit\n");
    printf("========================================\n");
    printf("Enter your choice: ");
}

int main()
{
    Book *bookCatalog = NULL;
    UserNode *userList = NULL;
    Queue *requestQueue = createQueue();
    Stack *transactionHistory = createStack();

    int choice, id, userId, bookId;
    char title[MAX_TITLE], author[MAX_AUTHOR], name[MAX_NAME], email[MAX_NAME], category[50];

    // Sample data for testing
    bookCatalog = insertBook(bookCatalog, 101, "The C Programming Language", "Kernighan & Ritchie", "Programming");
    bookCatalog = insertBook(bookCatalog, 105, "Data Structures and Algorithms", "Cormen", "Computer Science");
    bookCatalog = insertBook(bookCatalog, 103, "Operating Systems", "Silberschatz", "Computer Science");
    bookCatalog = insertBook(bookCatalog, 107, "Clean Code", "Robert Martin", "Programming");
    bookCatalog = insertBook(bookCatalog, 102, "The Pragmatic Programmer", "Hunt & Thomas", "Programming");

    userList = addUser(userList, 1, "Alice Smith", "alice@email.com");
    userList = addUser(userList, 2, "Bob Johnson", "bob@email.com");

    printf("Welcome to Library Management System!\n");
    printf("(Sample data loaded for testing)\n");

    while (1)
    {
        displayMenu();

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n')
                ;
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        while (getchar() != '\n')
            ;

        switch (choice)
        {
        case 1:  // Add Book
    printf("\nEnter Book ID: ");
    if (scanf("%d", &id) != 1 || id <= 0) {
        while (getchar() != '\n');
        printf("Invalid Book ID! Must be positive integer.\n");
        break;
    }
    while (getchar() != '\n');
    
    printf("Enter Book Title: ");
    fgets(title, MAX_TITLE, stdin);
    title[strcspn(title, "\n")] = 0;
    
    if (strlen(title) == 0) {
        printf("Title cannot be empty!\n");
        break;
    }
    
    printf("Enter Author Name: ");
    fgets(author, MAX_AUTHOR, stdin);
    author[strcspn(author, "\n")] = 0;
    
    if (strlen(author) == 0) {
        printf("Author name cannot be empty!\n");
        break;
    }
    
    printf("Enter Category: ");
    fgets(category, 50, stdin);
    category[strcspn(category, "\n")] = 0;
    
    if (strlen(category) == 0) {
        printf("Category cannot be empty!\n");
        break;
    }
    
    bookCatalog = insertBook(bookCatalog, id, title, author, category);
    printf("Book added successfully!\n");
    push(transactionHistory, 0, id, "Book Added");
    break;

        case 2:
            printf("\nEnter Book ID to delete: ");
            scanf("%d", &id);

            Book *toDelete = searchBook(bookCatalog, id);
            if (toDelete)
            {
                bookCatalog = deleteBook(bookCatalog, id);
                printf("Book deleted successfully!\n");
                push(transactionHistory, 0, id, "Book Deleted");
            }
            else
            {
                printf("Book not found!\n");
            }
            break;

        case 3:
            printf("\nEnter Book ID to search: ");
            scanf("%d", &id);

            Book *foundBook = searchBook(bookCatalog, id);
            if (foundBook)
            {
                printf("\n=== Book Found ===\n");
                printf("ID: %d\n", foundBook->id);
                printf("Title: %s\n", foundBook->title);
                printf("Author: %s\n", foundBook->author);
                printf("Category: %s\n", foundBook->category);
                printf("Status: %s\n", foundBook->isAvailable ? "Available" : "Borrowed");
                if (!foundBook->isAvailable)
                {
                    printf("Due Date: %s\n", foundBook->dueDate);
                }
            }
            else
            {
                printf("Book not found!\n");
            }
            break;

        case 4:
            printf("\n=== All Books in Catalog ===\n");
            displayBooks(bookCatalog);
            break;

        case 5:
            printf("\nEnter User ID: ");
            scanf("%d", &userId);
            while (getchar() != '\n')
                ;

            printf("Enter User Name: ");
            fgets(name, MAX_NAME, stdin);
            name[strcspn(name, "\n")] = 0;

            printf("Enter User Email: ");
            fgets(email, MAX_NAME, stdin);
            email[strcspn(email, "\n")] = 0;

            userList = addUser(userList, userId, name, email);
            printf("User added successfully!\n");
            break;

        case 6:
            printf("\nEnter User ID to delete: ");
            scanf("%d", &userId);

            userList = deleteUser(userList, userId);
            printf("User deleted successfully!\n");
            break;

        case 7:
            printf("\nEnter User ID to search: ");
            scanf("%d", &userId);

            UserNode *foundUser = searchUser(userList, userId);
            if (foundUser)
            {
                printf("\n=== User Found ===\n");
                printf("ID: %d\n", foundUser->userId);
                printf("Name: %s\n", foundUser->name);
                printf("Email: %s\n", foundUser->email);
            }
            else
            {
                printf("User not found!\n");
            }
            break;

        case 8:
            displayUsers(userList);
            break;

        case 9:
            printf("\nEnter User ID: ");
            scanf("%d", &userId);
            printf("Enter Book ID to borrow: ");
            scanf("%d", &bookId);

            UserNode *borrowUser = searchUser(userList, userId);
            Book *borrowBook = searchBook(bookCatalog, bookId);

            if (!borrowUser)
            {
                printf("User not found!\n");
            }
            else if (!borrowBook)
            {
                printf("Book not found!\n");
            }
            else if (!borrowBook->isAvailable)
            {
                printf("Book is already borrowed!\n");
                printf("Would you like to join the waiting queue? (1=Yes, 0=No): ");
                int joinQueue;
                scanf("%d", &joinQueue);
                if (joinQueue)
                {
                    enqueue(requestQueue, userId, bookId, borrowUser->name);
                }
            }
            else
            {
                borrowBook->isAvailable = 0;
                borrowBook->borrowedByUserId = userId;

                time_t now = time(NULL);
                struct tm *t = localtime(&now);
                char borrowDate[20], dueDate[20];
                strftime(borrowDate, sizeof(borrowDate), "%Y-%m-%d", t);

                addDays(borrowDate, 14, dueDate);
                strcpy(borrowBook->dueDate, dueDate);

                addBorrowRecord(borrowUser, bookId, borrowBook->title, borrowBook->category, borrowDate);

                printf("Book '%s' issued to %s successfully!\n",
                       borrowBook->title, borrowUser->name);
                printf("Due date: %s\n", dueDate);
                push(transactionHistory, userId, bookId, "Book Issued");
            }
            break;

        case 10:  // Return Book
    printf("\nEnter User ID: ");
    scanf("%d", &userId);
    printf("Enter Book ID to return: ");
    scanf("%d", &bookId);
    
    UserNode* returnUser = searchUser(userList, userId);
    Book* returnBook = searchBook(bookCatalog, bookId);
    
    if (!returnUser) {
        printf("User not found!\n");
    } else if (!returnBook) {
        printf("Book not found!\n");
    } else if (returnBook->isAvailable) {
        printf("This book was not borrowed!\n");
    } else if (returnBook->borrowedByUserId != userId) {
        printf("This book was not borrowed by you!\n");
    } else {
        time_t now = time(NULL);
        struct tm* t = localtime(&now);
        char returnDate[20];
        strftime(returnDate, sizeof(returnDate), "%Y-%m-%d", t);
        
        completeBorrowRecord(returnUser, bookId, returnDate);
        
        returnBook->isAvailable = 1;
        returnBook->borrowedByUserId = -1;
        strcpy(returnBook->dueDate, "");
        
        printf("Book '%s' returned by %s successfully!\n", 
               returnBook->title, returnUser->name);
        push(transactionHistory, userId, bookId, "Book Returned");
        
        // FIX: Check if next person in queue wants THIS book
        if (!isQueueEmpty(requestQueue)) {
            QueueNode* current = requestQueue->front;
            QueueNode* prev = NULL;
            
            // Find first user waiting for THIS book
            while (current != NULL) {
                if (current->bookId == bookId) {
                    // Found someone waiting for this book
                    printf("\nNotification: User %s (ID: %d) is next in queue for this book.\n",
                           current->userName, current->userId);
                    
                    // Remove from queue
                    if (prev == NULL) {
                        requestQueue->front = current->next;
                        if (requestQueue->front == NULL) {
                            requestQueue->rear = NULL;
                        }
                    } else {
                        prev->next = current->next;
                        if (current->next == NULL) {
                            requestQueue->rear = prev;
                        }
                    }
                    free(current);
                    break;
                }
                prev = current;
                current = current->next;
            }
        }
    }
    break;

        case 11:
            printf("\nEnter User ID: ");
            scanf("%d", &userId);
            printf("Enter Book ID to renew: ");
            scanf("%d", &bookId);

            if (renewBook(bookCatalog, bookId, userId))
            {
                push(transactionHistory, userId, bookId, "Book Renewed");
            }
            break;

        case 12:
        {
            time_t now = time(NULL);
            struct tm *t = localtime(&now);

            char currentDate[20];
            strftime(currentDate, sizeof(currentDate), "%Y-%m-%d", t);

            printf("\n=== Overdue Books (as of %s) ===\n", currentDate);
            displayOverdueBooks(bookCatalog, currentDate);
        }
        break;

        case 13:
            printf("\nEnter User ID: ");
            scanf("%d", &userId);
            printf("Enter Book ID: ");
            scanf("%d", &bookId);

            UserNode *queueUser = searchUser(userList, userId);
            Book *queueBook = searchBook(bookCatalog, bookId);

            if (!queueUser)
            {
                printf("User not found!\n");
            }
            else if (!queueBook)
            {
                printf("Book not found!\n");
            }
            else
            {
                enqueue(requestQueue, userId, bookId, queueUser->name);
            }
            break;

        case 14:
            displayQueue(requestQueue);
            break;

        case 15:
            printf("\nEnter User ID: ");
            scanf("%d", &userId);

            UserNode *historyUser = searchUser(userList, userId);
            if (historyUser)
            {
                displayBorrowHistory(historyUser);
            }
            else
            {
                printf("User not found!\n");
            }
            break;

        case 16:
            printf("\nEnter User ID: ");
            scanf("%d", &userId);

            UserNode *recUser = searchUser(userList, userId);
            if (recUser)
            {
                recommendBooks(bookCatalog, recUser);
            }
            else
            {
                printf("User not found!\n");
            }
            break;

        case 17:
            displayStack(transactionHistory);
            break;

        case 18:
            printf("\nCleaning up and exiting...\n");
            freeBooks(bookCatalog);
            freeUsers(userList);
            freeQueue(requestQueue);
            freeStack(transactionHistory);
            printf("Thank you for using Library Management System!\n");
            return 0;

        default:
            printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}