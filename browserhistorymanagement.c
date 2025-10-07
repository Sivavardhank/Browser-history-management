#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char url[100];
    struct Node* prev;
    struct Node* next;
} Node;

Node* head = NULL;
Node* tail = NULL;
Node* current = NULL;

// Function prototypes
void visitWebsite(char* url);
void displayHistory();
void deleteWebsite(char* url);
void moveForward();
void moveBackward();
void clearHistory();
void searchWebsite(char* url);
void sortHistory();

// ✅ Visit a new website
void visitWebsite(char* url) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->url, url);
    newNode->prev = tail;
    newNode->next = NULL;

    if (head == NULL) {
        head = tail = current = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
        current = newNode;
    }
    printf("Visited: %s\n", url);
}

// ✅ Display all browsing history
void displayHistory() {
    if (head == NULL) {
        printf("History is empty.\n");
        return;
    }
    Node* temp = head;
    printf("\nBrowsing History:\n");
    while (temp != NULL) {
        printf("%s -> ", temp->url);
        temp = temp->next;
    }
    printf("NULL\n");
}

// ✅ Delete a website from history
void deleteWebsite(char* url) {
    Node* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->url, url) == 0) {
            if (temp->prev) temp->prev->next = temp->next;
            if (temp->next) temp->next->prev = temp->prev;
            if (temp == head) head = temp->next;
            if (temp == tail) tail = temp->prev;
            free(temp);
            printf("Deleted: %s\n", url);
            return;
        }
        temp = temp->next;
    }
    printf("Website not found in history.\n");
}

// ✅ Move backward
void moveBackward() {
    if (current && current->prev) {
        current = current->prev;
        printf("Moved Backward: %s\n", current->url);
    } else {
        printf("No previous website.\n");
    }
}

// ✅ Move forward
void moveForward() {
    if (current && current->next) {
        current = current->next;
        printf("Moved Forward: %s\n", current->url);
    } else {
        printf("No forward website.\n");
    }
}

// ✅ Clear entire history
void clearHistory() {
    Node* temp = head;
    while (temp != NULL) {
        Node* next = temp->next;
        free(temp);
        temp = next;
    }
    head = tail = current = NULL;
    printf("History cleared.\n");
}

// ✅ Search website (Linear Search)
void searchWebsite(char* url) {
    Node* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->url, url) == 0) {
            printf("Website found: %s\n", url);
            return;
        }
        temp = temp->next;
    }
    printf("Website not found.\n");
}

// ✅ Sort history alphabetically (Bubble Sort)
void sortHistory() {
    if (!head) return;
    int swapped;
    Node* ptr;
    Node* lptr = NULL;

    do {
        swapped = 0;
        ptr = head;

        while (ptr->next != lptr) {
            if (strcmp(ptr->url, ptr->next->url) > 0) {
                char temp[100];
                strcpy(temp, ptr->url);
                strcpy(ptr->url, ptr->next->url);
                strcpy(ptr->next->url, temp);
                swapped = 1;
            }
            ptr = ptr->next;
        }
        lptr = ptr;
    } while (swapped);

    printf("History sorted alphabetically.\n");
}

// ✅ Main Menu
int main() {
    int choice;
    char url[100];

    while (1) {
        printf("\n========= Browser History Manager =========\n");
        printf("1. Visit a new website\n");
        printf("2. Delete a website from history\n");
        printf("3. Display all browsing history\n");
        printf("4. Move backward\n");
        printf("5. Move forward\n");
        printf("6. Search for a website\n");
        printf("7. Sort history alphabetically\n");
        printf("8. Clear all history\n");
        printf("9. Exit\n");
        printf("===========================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter website URL: ");
                scanf("%s", url);
                visitWebsite(url);
                break;
            case 2:
                printf("Enter website URL to delete: ");
                scanf("%s", url);
                deleteWebsite(url);
                break;
            case 3:
                displayHistory();
                break;
            case 4:
                moveBackward();
                break;
            case 5:
                moveForward();
                break;
            case 6:
                printf("Enter website URL to search: ");
                scanf("%s", url);
                searchWebsite(url);
                break;
            case 7:
                sortHistory();
                break;
            case 8:
                clearHistory();
                break;
            case 9:
                clearHistory(); // free memory before exit
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}