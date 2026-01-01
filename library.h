#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TITLE 100
#define MAX_AUTHOR 100
#define MAX_NAME 100

// Book structure for BST
typedef struct Book {
    int id;
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    char category[50];
    int isAvailable;
    int borrowedByUserId;
    char dueDate[20];
    struct Book* left;
    struct Book* right;
} Book;

// Queue node for book requests
typedef struct QueueNode {
    int userId;
    int bookId;
    char userName[MAX_NAME];
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
} Queue;

// Stack node for transaction history
typedef struct StackNode {
    int userId;
    int bookId;
    char action[20];  //borrowed returned..
    char timestamp[50];
    struct StackNode* next;
} StackNode;

typedef struct Stack {
    StackNode* top;
} Stack;

// Borrowing history record
typedef struct BorrowRecord {
    int bookId;
    char bookTitle[MAX_TITLE];
    char category[50];
    char borrowDate[20];
    char returnDate[20];
    struct BorrowRecord* next;
} BorrowRecord;

// Linked list node for user records
typedef struct UserNode {
    int userId;
    char name[MAX_NAME];
    char email[MAX_NAME];
    BorrowRecord* borrowHistory;
    struct UserNode* next;
} UserNode;

// BST Functions
Book* createBook(int id, const char* title, const char* author, const char* category);
Book* insertBook(Book* root, int id, const char* title, const char* author, const char* category);
Book* searchBook(Book* root, int id);
Book* deleteBook(Book* root, int id);
Book* findMin(Book* root);
void displayBooks(Book* root);
void freeBooks(Book* root);
void displayOverdueBooks(Book* root, const char* currentDate);
int renewBook(Book* root, int bookId, int userId);

// Date utility function - ADDED THIS!
void addDays(const char* startDate, int days, char* resultDate);

// Queue Functions
Queue* createQueue();
void enqueue(Queue* q, int userId, int bookId, const char* userName);
QueueNode* dequeue(Queue* q);
void displayQueue(Queue* q);
void freeQueue(Queue* q);
int isQueueEmpty(Queue* q);

// Stack Functions
Stack* createStack();
void push(Stack* s, int userId, int bookId, const char* action);
StackNode* pop(Stack* s);
void displayStack(Stack* s);
void freeStack(Stack* s);
int isStackEmpty(Stack* s);

// Linked List Functions
UserNode* createUser(int userId, const char* name, const char* email);
UserNode* addUser(UserNode* head, int userId, const char* name, const char* email);
UserNode* searchUser(UserNode* head, int userId);
UserNode* deleteUser(UserNode* head, int userId);
void displayUsers(UserNode* head);
void freeUsers(UserNode* head);
void addBorrowRecord(UserNode* user, int bookId, const char* title, const char* category, const char* borrowDate);
void completeBorrowRecord(UserNode* user, int bookId, const char* returnDate);
void displayBorrowHistory(UserNode* user);
void recommendBooks(Book* root, UserNode* user);
void recommendBooksByCategory(Book* root, const char* category, int userId);

#endif