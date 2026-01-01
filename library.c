#include "library.h"

// ============ BST Functions ============

Book* createBook(int id, const char* title, const char* author, const char* category) {
    Book* newBook = (Book*)malloc(sizeof(Book));
    if (!newBook) {
        printf("Memory allocation failed!!\n");
        return NULL;
    }
    newBook->id = id;
    strncpy(newBook->title, title, MAX_TITLE - 1);
    newBook->title[MAX_TITLE - 1] = '\0';
    strncpy(newBook->author, author, MAX_AUTHOR - 1);
    newBook->author[MAX_AUTHOR - 1] = '\0';
    strncpy(newBook->category, category, 49);
    newBook->category[49] = '\0';
    newBook->isAvailable = 1;
    newBook->borrowedByUserId = -1;
    strcpy(newBook->dueDate, "");
    newBook->left = NULL;
    newBook->right = NULL;
    return newBook;
}

Book* insertBook(Book* root, int id, const char* title, const char* author, const char* category) {
    if (root == NULL) {
        return createBook(id, title, author, category);
    }
    
    if (id < root->id) {
        root->left = insertBook(root->left, id, title, author, category);
    } else if (id > root->id) {
        root->right = insertBook(root->right, id, title, author, category);
    } else {
        printf("Book with ID %d already exists!\n", id);
    }
    
    return root;
}

Book* searchBook(Book* root, int id) {
    if (root == NULL) {
        return NULL;
    }
    if (root->id == id) {
        return root;
    }
    
    if (id < root->id) {
        return searchBook(root->left, id);
    }
    
    return searchBook(root->right, id);
}

Book* findMin(Book* root) {
    while (root && root->left != NULL) {
        root = root->left;
    }
    return root;
}

Book* deleteBook(Book* root, int id) {
    if (root == NULL) {
        return root;
    }
    
    if (id < root->id) {
        root->left = deleteBook(root->left, id);
    } else if (id > root->id) {
        root->right = deleteBook(root->right, id);
    } else {
        if (root->left == NULL) {
            Book* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Book* temp = root->left;
            free(root);
            return temp;
        }
        
        Book* temp = findMin(root->right);
        root->id = temp->id;
        strcpy(root->title, temp->title);
        strcpy(root->author, temp->author);
        strcpy(root->category, temp->category);
        root->isAvailable = temp->isAvailable;
        root->borrowedByUserId = temp->borrowedByUserId;
        strcpy(root->dueDate, temp->dueDate);
        root->right = deleteBook(root->right, temp->id);
    }
    
    return root;
}

void displayBooks(Book* root) {  //inorder traversal
    if (root != NULL) {
        displayBooks(root->left);
        printf("ID: %d | Title: %s | Author: %s | Category: %s | Status: %s", 
               root->id, root->title, root->author, root->category,
               root->isAvailable ? "Available" : "Borrowed");
        if (!root->isAvailable) {
            printf(" | Due: %s", root->dueDate);
        }
        printf("\n");
        displayBooks(root->right);
    }
}

void freeBooks(Book* root) { //deletes the entire book tree having all books
    if (root != NULL) {
        freeBooks(root->left);
        freeBooks(root->right);
        free(root);
    }
}

int isOverdue(const char* dueDate, const char* currentDate) {
    return strcmp(dueDate, currentDate) < 0;
}

void displayOverdueBooks(Book* root, const char* currentDate) {
    if (root != NULL) {
        displayOverdueBooks(root->left, currentDate);
        if (!root->isAvailable && isOverdue(root->dueDate, currentDate)) {
            printf("ID: %d | Title: %s | Due: %s | OVERDUE!\n", 
                   root->id, root->title, root->dueDate);
        }
        displayOverdueBooks(root->right, currentDate);
    }
}

//Calculates a new date by adding a specified number of days to a starting date
void addDays(const char* startDate, int days, char* resultDate) {
    if (days < 0) {
        strcpy(resultDate, startDate);
        return;
    }
    
    int year, month, day;
    sscanf(startDate, "%d-%d-%d", &year, &month, &day);
    
    day += days;
    
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        daysInMonth[1] = 29;
    }
    
    while (day > daysInMonth[month - 1]) {
        day -= daysInMonth[month - 1];
        month++;
        if (month > 12) {
            month = 1;
            year++;
            if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
                daysInMonth[1] = 29;
            } else {
                daysInMonth[1] = 28;
            }
        }
    }
    
    sprintf(resultDate, "%04d-%02d-%02d", year, month, day);
}

int renewBook(Book* root, int bookId, int userId) {
    Book* book = searchBook(root, bookId);
    
    if (!book) {
        printf("Book not found!\n");
        return 0;
    }
    
    if (book->isAvailable) {
        printf("Book is not currently borrowed!\n");
        return 0;
    }
    
    if (book->borrowedByUserId != userId) {
        printf("This book is not borrowed by you!\n");
        return 0;
    }
    //extends the due date by 14 days and allows only the borrowed user to renew it
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    char currentDate[20];
    strftime(currentDate, sizeof(currentDate), "%Y-%m-%d", t);
    
    if (isOverdue(book->dueDate, currentDate)) {
        printf("Cannot renew overdue book! Please return it first.\n");
        return 0;
    }
    
    char newDueDate[20];
    addDays(book->dueDate, 14, newDueDate);
    strcpy(book->dueDate, newDueDate);
    
    printf("Book renewed successfully! New due date: %s\n", book->dueDate);
    return 1;
}

// ============ Queue Functions ============
//For waiting list management

//Initializes an empty queue for managing book requests.
Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    if (!q) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    q->front = NULL;
    q->rear = NULL;
    return q;
}

//Adds a user to the end of the waiting queue for a specific book.
void enqueue(Queue* q, int userId, int bookId, const char* userName) {
    if (!q) return;
    
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        return;
    }
    
    newNode->userId = userId;
    newNode->bookId = bookId;
    strncpy(newNode->userName, userName, MAX_NAME - 1);
    newNode->userName[MAX_NAME - 1] = '\0';
    newNode->next = NULL;
    
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    
    printf("User %s added to waiting queue for book ID %d\n", userName, bookId);
}

//Removes and returns the user at the front of the queue.
QueueNode* dequeue(Queue* q) {
    if (!q || q->front == NULL) {
        return NULL;
    }
    
    QueueNode* temp = q->front;
    q->front = q->front->next;
    
    if (q->front == NULL) {
        q->rear = NULL;
    }
    
    return temp;
}

//Shows all users waiting in line for books, with their position.
void displayQueue(Queue* q) {
    if (!q || q->front == NULL) {
        printf("Queue is empty.\n");
        return;
    }
    
    printf("\n=== Book Request Queue ===\n");
    QueueNode* current = q->front;
    int position = 1;
    
    while (current != NULL) {
        printf("%d. User: %s (ID: %d) waiting for Book ID: %d\n", 
               position++, current->userName, current->userId, current->bookId);
        current = current->next;
    }
}

//Checks if there are any users in the queue.
int isQueueEmpty(Queue* q) {
    return (!q || q->front == NULL);
}

//Deallocates all queue nodes.
void freeQueue(Queue* q) {
    if (!q) return;
    
    while (q->front != NULL) {
        QueueNode* temp = dequeue(q);
        free(temp);
    }
    free(q);
}

// ============ Stack Functions ============
//Transaction History


//empty stack for tracking recent transactions
Stack* createStack() {
    Stack* s = (Stack*)malloc(sizeof(Stack));
    if (!s) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    s->top = NULL;
    return s;
}


//Adds a new transaction (borrow/return action) to the top of the stack with a timestamp.
void push(Stack* s, int userId, int bookId, const char* action) {
    if (!s) return;
    
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        return;
    }
    
    newNode->userId = userId;
    newNode->bookId = bookId;
    strncpy(newNode->action, action, 19);
    newNode->action[19] = '\0';
    
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(newNode->timestamp, sizeof(newNode->timestamp), "%Y-%m-%d %H:%M:%S", t);
    
    newNode->next = s->top;
    s->top = newNode;
}

//Removes and returns the most recent transaction from the stack.
StackNode* pop(Stack* s) {
    if (!s || s->top == NULL) {
        return NULL;
    }
    
    StackNode* temp = s->top;
    s->top = s->top->next;
    return temp;
}

//Shows the 10 most recent transactions
void displayStack(Stack* s) {
    if (!s || s->top == NULL) {
        printf("Transaction history is empty.\n");
        return;
    }
    
    printf("\n=== Transaction History (Most Recent First) ===\n");
    StackNode* current = s->top;
    int count = 1;
    
    while (current != NULL && count <= 10) {
        printf("%d. [%s] User ID: %d | Book ID: %d | Action: %s\n", 
               count++, current->timestamp, current->userId, 
               current->bookId, current->action);
        current = current->next;
    }
}

int isStackEmpty(Stack* s) {
    return (!s || s->top == NULL);
}

//Deallocates all stack nodes.
void freeStack(Stack* s) {
    if (!s) return;
    
    while (s->top != NULL) {
        StackNode* temp = pop(s);
        free(temp);
    }
    free(s);
}

// ============ Linked List Functions ============
//User Management

UserNode* createUser(int userId, const char* name, const char* email) {
    UserNode* newUser = (UserNode*)malloc(sizeof(UserNode));
    if (!newUser) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    
    newUser->userId = userId;
    strncpy(newUser->name, name, MAX_NAME - 1);
    newUser->name[MAX_NAME - 1] = '\0';
    strncpy(newUser->email, email, MAX_NAME - 1);
    newUser->email[MAX_NAME - 1] = '\0';
    newUser->borrowHistory = NULL;
    newUser->next = NULL;
    
    return newUser;
}


//Appends a new user to the end of the linked list, checking for duplicate IDs.

UserNode* addUser(UserNode* head, int userId, const char* name, const char* email) {
    UserNode* newUser = createUser(userId, name, email);
    if (!newUser) return head;
    
    if (head == NULL) {
        return newUser;
    }
    
    UserNode* current = head;
    while (current->next != NULL) {
        if (current->userId == userId) {
            printf("User with ID %d already exists!\n", userId);
            free(newUser);
            return head;
        }
        current = current->next;
    }
    
    if (current->userId == userId) {
        printf("User with ID %d already exists!\n", userId);
        free(newUser);
        return head;
    }
    
    current->next = newUser;
    return head;
}

UserNode* searchUser(UserNode* head, int userId) {
    UserNode* current = head;
    
    while (current != NULL) {
        if (current->userId == userId) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

//Removes a user from the linked list by ID.
UserNode* deleteUser(UserNode* head, int userId) {
    if (head == NULL) {
        return NULL;
    }
    
    if (head->userId == userId) {
        UserNode* temp = head->next;
        free(head);
        return temp;
    }
    
    UserNode* current = head;
    while (current->next != NULL && current->next->userId != userId) {
        current = current->next;
    }
    
    if (current->next == NULL) {
        printf("User with ID %d not found!\n", userId);
        return head;
    }
    
    UserNode* temp = current->next;
    current->next = temp->next;
    free(temp);
    
    return head;
}

void displayUsers(UserNode* head) {
    if (head == NULL) {
        printf("No users in the system.\n");
        return;
    }
    
    printf("\n=== User Records ===\n");
    UserNode* current = head;
    
    while (current != NULL) {
        printf("ID: %d | Name: %s | Email: %s\n", 
               current->userId, current->name, current->email);
        current = current->next;
    }
}

//Deallocates all user nodes and their associated borrow records.
void freeUsers(UserNode* head) {
    while (head != NULL) {
        UserNode* temp = head;
        head = head->next;
        
        BorrowRecord* record = temp->borrowHistory;
        while (record != NULL) {
            BorrowRecord* tempRecord = record;
            record = record->next;
            free(tempRecord);
        }
        
        free(temp);
    }
}

//Creates a new borrow record and adds it to a user's history when they borrow a book.
void addBorrowRecord(UserNode* user, int bookId, const char* title, const char* category, const char* borrowDate) {
    if (!user) return;
    
    BorrowRecord* newRecord = (BorrowRecord*)malloc(sizeof(BorrowRecord));
    if (!newRecord) {
        printf("Memory allocation failed!\n");
        return;
    }
    
    newRecord->bookId = bookId;
    strncpy(newRecord->bookTitle, title, MAX_TITLE - 1);
    newRecord->bookTitle[MAX_TITLE - 1] = '\0';
    strncpy(newRecord->category, category, 49);
    newRecord->category[49] = '\0';
    strncpy(newRecord->borrowDate, borrowDate, 19);
    newRecord->borrowDate[19] = '\0';
    strcpy(newRecord->returnDate, "");
    
    newRecord->next = user->borrowHistory;
    user->borrowHistory = newRecord;
}

//Updates a borrow record with the return date when a book is returned.
void completeBorrowRecord(UserNode* user, int bookId, const char* returnDate) {
    if (!user) return;
    
    BorrowRecord* record = user->borrowHistory;
    while (record != NULL) {
        if (record->bookId == bookId && strcmp(record->returnDate, "") == 0) {
            strncpy(record->returnDate, returnDate, 19);
            record->returnDate[19] = '\0';
            return;
        }
        record = record->next;
    }
}

//Shows all books a user has borrowed, including dates and return status.
void displayBorrowHistory(UserNode* user) {
    if (!user || !user->borrowHistory) {
        printf("No borrowing history found.\n");
        return;
    }
    
    printf("\n=== Borrowing History for %s ===\n", user->name);
    BorrowRecord* record = user->borrowHistory;
    int count = 1;
    
    while (record != NULL) {
        printf("%d. Book ID: %d | Title: %s | Category: %s\n", 
               count++, record->bookId, record->bookTitle, record->category);
        printf("   Borrowed: %s | Returned: %s\n", 
               record->borrowDate, 
               strcmp(record->returnDate, "") == 0 ? "Not yet returned" : record->returnDate);
        record = record->next;
    }
}

//Analyzes a user's borrowing history to find their favorite category, then suggests available books from that category.
void recommendBooks(Book* root, UserNode* user) {
    if (!user) {
        printf("User not found!\n");
        return;
    }
    
    if (!user->borrowHistory) {
        printf("\nNo borrowing history available for recommendations.\n");
        printf("Try borrowing some books first!\n");
        return;
    }
    
    char favoriteCategories[10][50];
    int categoryCount[10] = {0};
    int uniqueCategories = 0;
    
    BorrowRecord* record = user->borrowHistory;
    while (record != NULL) {
        int found = 0;
        for (int i = 0; i < uniqueCategories; i++) {
            if (strcmp(favoriteCategories[i], record->category) == 0) {
                categoryCount[i]++;
                found = 1;
                break;
            }
        }
        if (!found && uniqueCategories < 10) {
            strcpy(favoriteCategories[uniqueCategories], record->category);
            categoryCount[uniqueCategories] = 1;
            uniqueCategories++;
        }
        record = record->next;
    }
    
    int maxCount = 0;
    int maxIndex = 0;
    for (int i = 0; i < uniqueCategories; i++) {
        if (categoryCount[i] > maxCount) {
            maxCount = categoryCount[i];
            maxIndex = i;
        }
    }
    
    printf("\n=== Book Recommendations for %s ===\n", user->name);
    printf("Based on your interest in '%s' category:\n\n", favoriteCategories[maxIndex]);
    
    recommendBooksByCategory(root, favoriteCategories[maxIndex], user->userId);
}

//Helper function that traverses the BST to find and display available books in a specific category

void recommendBooksByCategory(Book* root, const char* category, int userId) {
    if (root != NULL) {
        recommendBooksByCategory(root->left, category, userId);
        
        if (strcmp(root->category, category) == 0 && root->isAvailable) {
            printf("ID: %d | Title: %s | Author: %s\n", 
                   root->id, root->title, root->author);
        }
        
        recommendBooksByCategory(root->right, category, userId);
    }
}