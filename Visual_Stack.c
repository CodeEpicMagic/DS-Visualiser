#include <stdio.h>
#include <stdlib.h>

#define MAX 10

struct Stack
{
    int items[MAX];
    int top;
};

void initializeStack(struct Stack *s)
{
    s->top = -1;
};

int isFull(struct Stack *s)
{
    return (s->top == MAX - 1);
}

int isEmpty(struct Stack *s)
{
    return (s->top == -1);
}

void push(struct Stack *s, int value)
{
    if (isFull(s))
    {
        printf("\n-----STACK OVERFLOW-----");
        printf("\n Cannot push value : %d\n", value);
    }
    else
    {
        s->top++;
        s->items[s->top] = value;
        printf("\nPushed %d onto the stack.\n", value);
    }
}

void pop(struct Stack *s)
{
    if (isEmpty(s))
    {
        printf("\n-----STACK UNDERFLOW-----\n");
        printf(" Nothing to pop\n");
    }
    else
    {
        printf("\nPopped %d from the stack.\n", s->items[s->top]);
        s->top--;
    }
}

void display(struct Stack *s)
{
    printf("\n--- CURRENT STACK ---\n");
    if (isEmpty(s))
    {
        printf("|     EMPTY     |\n");
    }
    else
    {
        for (int i = s->top; i >= 0; i--)
        {
            printf("|      %d       |", s->items[i]);
            if (i == s->top)
                printf(" <-- TOP");
            printf("\n+---------------+\n");
        }
    }
    printf("---------------------\n");
}

// --- QUEUE COMPONENTS ---

struct Queue
{
    int items[MAX];
    int front;
    int rear;
};

void initializeQueue(struct Queue *q)
{
    q->front = -1;
    q->rear = -1;
}

int isQueueFull(struct Queue *q)
{
    return (q->rear == MAX - 1);
}

int isQueueEmpty(struct Queue *q)
{
    // It's empty if it hasn't been used, or if front has passed rear
    return (q->front == -1 || q->front > q->rear);
}

void enqueue(struct Queue *q, int value)
{
    if (isQueueFull(q))
    {
        printf("\n-----QUEUE OVERFLOW-----\n");
        printf(" Cannot enqueue value : %d\n", value);
    }
    else
    {
        // If queue is initially empty, set front to 0
        if (q->front == -1)
            q->front = 0;
            
        q->rear++;
        q->items[q->rear] = value;
        printf("\nEnqueued %d into the queue.\n", value);
    }
}

void dequeue(struct Queue *q)
{
    if (isQueueEmpty(q))
    {
        printf("\n-----QUEUE UNDERFLOW-----\n");
        printf(" Nothing to dequeue\n");
    }
    else
    {
        printf("\nDequeued %d from the queue.\n", q->items[q->front]);
        q->front++;
        
        // Optional: Reset the queue if it becomes empty to save space
        if (q->front > q->rear) {
            q->front = -1;
            q->rear = -1;
        }
    }
}

void displayQueue(struct Queue *q)
{
    printf("\n--- CURRENT QUEUE ---\n");
    if (isQueueEmpty(q))
    {
        printf("[ EMPTY ]\n");
    }
    else
    {
        printf("FRONT -> ");
        for (int i = q->front; i <= q->rear; i++)
        {
            printf("[ %d ] ", q->items[i]);
        }
        printf("<- REAR\n");
    }
    printf("\n---------------------\n");
}


// --- SINGLY LINKED LIST COMPONENTS ---

struct Node
{
    int data;
    struct Node *next;
};

// Inserts a new node at the end of the list
void insertNode(struct Node **head, int value)
{
    // Dynamically allocate memory for the new node
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }
    
    newNode->data = value;
    newNode->next = NULL;

    // If the list is empty, make the new node the head
    if (*head == NULL)
    {
        *head = newNode;
        printf("\nInserted %d as the first node.\n", value);
        return;
    }

    // Otherwise, traverse to the last node and append
    struct Node *temp = *head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = newNode;
    printf("\nInserted %d at the end of the list.\n", value);
}

// Deletes the node at the beginning of the list (for simplicity)
void deleteNode(struct Node **head)
{
    if (*head == NULL)
    {
        printf("\n-----LIST IS EMPTY-----\n");
        printf(" Nothing to delete.\n");
        return;
    }

    struct Node *temp = *head;
    printf("\nDeleted %d from the list.\n", temp->data);
    
    // Move the head pointer to the next node and free the old head
    *head = (*head)->next;
    free(temp);
}

// Visualizes the linked list
void displayList(struct Node *head)
{
    printf("\n--- CURRENT LINKED LIST ---\n");
    if (head == NULL)
    {
        printf("HEAD -> NULL\n");
    }
    else
    {
        printf("HEAD -> ");
        struct Node *temp = head;
        while (temp != NULL)
        {
            printf("[ %d | * ] -> ", temp->data);
            temp = temp->next;
        }
        printf("NULL\n");
    }
    printf("---------------------------\n");
}

// Circular queue

// --- CIRCULAR QUEUE COMPONENTS ---

struct CircularQueue
{
    int items[MAX];
    int front;
    int rear;
};

void initializeCQ(struct CircularQueue *cq)
{
    cq->front = -1;
    cq->rear = -1;
}

int isCQFull(struct CircularQueue *cq)
{
    // It's full if the next position after rear is the front
    return ((cq->rear + 1) % MAX == cq->front);
}

int isCQEmpty(struct CircularQueue *cq)
{
    return (cq->front == -1);
}

void enqueueCQ(struct CircularQueue *cq, int value)
{
    if (isCQFull(cq))
    {
        printf("\n-----CIRCULAR QUEUE OVERFLOW-----\n");
        printf(" Cannot enqueue value : %d\n", value);
    }
    else
    {
        // If queue is initially empty, set front to 0
        if (cq->front == -1) 
        {
            cq->front = 0;
        }
        
        // Wrap rear around using modulo arithmetic
        cq->rear = (cq->rear + 1) % MAX;
        cq->items[cq->rear] = value;
        printf("\nEnqueued %d into the circular queue.\n", value);
    }
}

void dequeueCQ(struct CircularQueue *cq)
{
    if (isCQEmpty(cq))
    {
        printf("\n-----CIRCULAR QUEUE UNDERFLOW-----\n");
        printf(" Nothing to dequeue\n");
    }
    else
    {
        printf("\nDequeued %d from the circular queue.\n", cq->items[cq->front]);
        
        // If there was only one element left, reset the queue to empty
        if (cq->front == cq->rear)
        {
            cq->front = -1;
            cq->rear = -1;
        }
        else
        {
            // Wrap front around using modulo arithmetic
            cq->front = (cq->front + 1) % MAX;
        }
    }
}

void displayCQ(struct CircularQueue *cq)
{
    printf("\n--- CURRENT CIRCULAR QUEUE ---\n");
    if (isCQEmpty(cq))
    {
        printf("[ EMPTY ]\n");
    }
    else
    {
        printf("FRONT -> ");
        int i = cq->front;
        
        // We use a while loop because rear might be physically behind front in the array
        while (1)
        {
            printf("[ %d ] ", cq->items[i]);
            if (i == cq->rear)
                break;
            i = (i + 1) % MAX;
        }
        printf("<- REAR\n");
    }
    printf("------------------------------\n");
}


// --- DOUBLY LINKED LIST COMPONENTS ---

struct DNode
{
    int data;
    struct DNode *prev;
    struct DNode *next;
};

// Inserts a new node at the end of the doubly linked list
void insertDNode(struct DNode **head, int value)
{
    struct DNode *newNode = (struct DNode *)malloc(sizeof(struct DNode));
    if (newNode == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }
    
    newNode->data = value;
    newNode->next = NULL;
    newNode->prev = NULL;

    // If the list is empty, the new node becomes the head
    if (*head == NULL)
    {
        *head = newNode;
        printf("\nInserted %d as the first node.\n", value);
        return;
    }

    // Traverse to the last node
    struct DNode *temp = *head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    
    // Link the new node to the end of the list
    temp->next = newNode;
    newNode->prev = temp;
    printf("\nInserted %d at the end of the list.\n", value);
}

// Deletes the node at the beginning of the list
void deleteDNode(struct DNode **head)
{
    if (*head == NULL)
    {
        printf("\n-----LIST IS EMPTY-----\n");
        printf(" Nothing to delete.\n");
        return;
    }

    struct DNode *temp = *head;
    printf("\nDeleted %d from the list.\n", temp->data);
    
    // Move the head pointer forward
    *head = (*head)->next;
    
    // If the list is not empty after deletion, update the new head's prev pointer
    if (*head != NULL)
    {
        (*head)->prev = NULL;
    }
    
    free(temp);
}

// Visualizes the doubly linked list
void displayDList(struct DNode *head)
{
    printf("\n--- CURRENT DOUBLY LINKED LIST ---\n");
    if (head == NULL)
    {
        printf("NULL\n");
    }
    else
    {
        printf("NULL <- ");
        struct DNode *temp = head;
        while (temp != NULL)
        {
            printf("[ %d ]", temp->data);
            if (temp->next != NULL)
            {
                printf(" <-> "); // Show double links
            }
            else
            {
                printf(" -> ");  // Final link to NULL
            }
            temp = temp->next;
        }
        printf("NULL\n");
    }
    printf("----------------------------------\n");
}




// --- BINARY SEARCH TREE COMPONENTS ---

struct TreeNode
{
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
};

// Recursive function to insert a new node
struct TreeNode* insertBST(struct TreeNode *root, int value)
{
    // If the tree/subtree is empty, return a new node
    if (root == NULL)
    {
        struct TreeNode *newNode = (struct TreeNode *)malloc(sizeof(struct TreeNode));
        if (newNode == NULL)
        {
            printf("\nMemory allocation failed!\n");
            return NULL;
        }
        newNode->data = value;
        newNode->left = NULL;
        newNode->right = NULL;
        printf("\nInserted %d into the BST.\n", value);
        return newNode;
    }

    // Otherwise, recur down the tree
    if (value < root->data)
    {
        root->left = insertBST(root->left, value);
    }
    else if (value > root->data)
    {
        root->right = insertBST(root->right, value);
    }
    else
    {
        printf("\nValue %d already exists in the BST! (Duplicates not allowed)\n", value);
    }

    return root;
}

// Search for a value in the BST
void searchBST(struct TreeNode *root, int value)
{
    if (root == NULL)
    {
        printf("\nValue %d NOT FOUND in the BST.\n", value);
        return;
    }
    if (root->data == value)
    {
        printf("\nValue %d FOUND in the BST!\n", value);
        return;
    }
    if (value < root->data)
    {
        searchBST(root->left, value);
    }
    else
    {
        searchBST(root->right, value);
    }
}

// Helper function to print the tree rotated 90 degrees
void printTreeHelper(struct TreeNode *root, int space)
{
    if (root == NULL) return;

    int spacing = 5; // Distance between levels
    space += spacing;

    // Process right child first (prints at the top)
    printTreeHelper(root->right, space);

    // Print current node after spacing
    printf("\n");
    for (int i = spacing; i < space; i++)
    {
        printf(" ");
    }
    printf("%d\n", root->data);

    // Process left child (prints at the bottom)
    printTreeHelper(root->left, space);
}

// Visualizes the BST
void displayBST(struct TreeNode *root)
{
    printf("\n--- CURRENT BST (Rotated 90 Deg) ---\n");
    if (root == NULL)
    {
        printf("EMPTY\n");
    }
    else
    {
        printTreeHelper(root, 0);
        printf("\n(Tip: Read top-to-bottom as Right-Root-Left)\n");
    }
    printf("------------------------------------\n");
}

// Recursive function to free memory
void freeBST(struct TreeNode *root)
{
    if (root == NULL) return;
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}

void displayMenu()
{
    printf("\n==============================\n");
    printf("   DATA STRUCTURE VISUALIZER   \n");
    printf("==============================\n");
    printf("1. Stack (LIFO)\n");
    printf("2. Queue (FIFO)\n");
    printf("3. Singly Linked List\n");
    printf("4. Circular Queue\n");
    printf("5. Doubly Linked List\n");
    printf("6. Binary Search Tree (BST)\n");
    printf("7. Exit\n");
    printf("------------------------------\n");
    printf("Enter your choice: ");
}

int main()
{
    int choice;

    while (1)
    {
        displayMenu();

        // Handling non-integer input to prevent infinite loops
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n')
                ; // Clear the input buffer
            continue;
        }

        switch (choice)
        {
        case 1:
            {
            printf("\nLaunching Stack Visualizer...\n");
            // Call your stack_init() or stack_menu() function here
            struct Stack s;
            initializeStack(&s);
            int choice, value;

            while (1)
            {
                display(&s);
                printf("\n1. Push\n2. Pop\n3. Exit\nEnter choice: ");
                scanf("%d", &choice);

                switch (choice)
                {
                case 1:
                    printf("Enter value to push: ");
                    scanf("%d", &value);
                    push(&s, value);
                    break;
                case 2:
                    pop(&s);
                    break;
                case 3:
                    printf("Exiting...\n");
                    exit(0);
                default:
                    printf("Invalid choice!\n");
                }
            }
            break;
        }
        case 2:
        {
            printf("\nLaunching Queue Visualizer...\n");
            struct Queue q;
            initializeQueue(&q);
            int qChoice, qValue;

            while (1)
            {
                displayQueue(&q);
                printf("\n1. Enqueue\n2. Dequeue\n3. Return to Main Menu\nEnter choice: ");
                
                if (scanf("%d", &qChoice) != 1)
                {
                    printf("Invalid input!\n");
                    while (getchar() != '\n'); 
                    continue;
                }

                if (qChoice == 1)
                {
                    printf("Enter value to enqueue: ");
                    scanf("%d", &qValue);
                    enqueue(&q, qValue);
                }
                else if (qChoice == 2)
                {
                    dequeue(&q);
                }
                else if (qChoice == 3)
                {
                    printf("Returning to Main Menu...\n");
                    break; // Breaks out of the queue loop, returning to main menu
                }
                else
                {
                    printf("Invalid choice!\n");
                }
            }
            break;
        }

        case 3:
        {
            printf("\nLaunching Linked List Visualizer...\n");
            struct Node *head = NULL;
            int llChoice, llValue;

            while (1)
            {
                displayList(head);
                printf("\n1. Insert (at end)\n2. Delete (from beginning)\n3. Return to Main Menu\nEnter choice: ");
                
                if (scanf("%d", &llChoice) != 1)
                {
                    printf("Invalid input!\n");
                    while (getchar() != '\n'); 
                    continue;
                }

                if (llChoice == 1)
                {
                    printf("Enter value to insert: ");
                    scanf("%d", &llValue);
                    insertNode(&head, llValue);
                }
                else if (llChoice == 2)
                {
                    deleteNode(&head);
                }
                else if (llChoice == 3)
                {
                    // Clean up memory before exiting back to the main menu
                    struct Node *temp;
                    while (head != NULL)
                    {
                        temp = head;
                        head = head->next;
                        free(temp);
                    }
                    printf("Returning to Main Menu...\n");
                    break;
                }
                else
                {
                    printf("Invalid choice!\n");
                }
            }
            break;
        }

        case 4:
        {
            printf("\nLaunching Circular Queue Visualizer...\n");
            struct CircularQueue cq;
            initializeCQ(&cq);
            int cqChoice, cqValue;

            while (1)
            {
                displayCQ(&cq);
                printf("\n1. Enqueue\n2. Dequeue\n3. Return to Main Menu\nEnter choice: ");
                
                if (scanf("%d", &cqChoice) != 1)
                {
                    printf("Invalid input!\n");
                    while (getchar() != '\n'); 
                    continue;
                }

                if (cqChoice == 1)
                {
                    printf("Enter value to enqueue: ");
                    scanf("%d", &cqValue);
                    enqueueCQ(&cq, cqValue);
                }
                else if (cqChoice == 2)
                {
                    dequeueCQ(&cq);
                }
                else if (cqChoice == 3)
                {
                    printf("Returning to Main Menu...\n");
                    break; 
                }
                else
                {
                    printf("Invalid choice!\n");
                }
            }
            break;
        }

        case 5:
        {
            printf("\nLaunching Doubly Linked List Visualizer...\n");
            struct DNode *dHead = NULL;
            int dllChoice, dllValue;

            while (1)
            {
                displayDList(dHead);
                printf("\n1. Insert (at end)\n2. Delete (from beginning)\n3. Return to Main Menu\nEnter choice: ");
                
                if (scanf("%d", &dllChoice) != 1)
                {
                    printf("Invalid input!\n");
                    while (getchar() != '\n'); 
                    continue;
                }

                if (dllChoice == 1)
                {
                    printf("Enter value to insert: ");
                    scanf("%d", &dllValue);
                    insertDNode(&dHead, dllValue);
                }
                else if (dllChoice == 2)
                {
                    deleteDNode(&dHead);
                }
                else if (dllChoice == 3)
                {
                    // Clean up memory before exiting back to the main menu
                    struct DNode *temp;
                    while (dHead != NULL)
                    {
                        temp = dHead;
                        dHead = dHead->next;
                        free(temp);
                    }
                    printf("Returning to Main Menu...\n");
                    break;
                }
                else
                {
                    printf("Invalid choice!\n");
                }
            }
            break;
        }

        case 6:
        {
            printf("\nLaunching Binary Search Tree Visualizer...\n");
            struct TreeNode *bstRoot = NULL;
            int bstChoice, bstValue;

            while (1)
            {
                displayBST(bstRoot);
                printf("\n1. Insert\n2. Search\n3. Return to Main Menu\nEnter choice: ");
                
                if (scanf("%d", &bstChoice) != 1)
                {
                    printf("Invalid input!\n");
                    while (getchar() != '\n'); 
                    continue;
                }

                if (bstChoice == 1)
                {
                    printf("Enter value to insert: ");
                    scanf("%d", &bstValue);
                    bstRoot = insertBST(bstRoot, bstValue);
                }
                else if (bstChoice == 2)
                {
                    printf("Enter value to search: ");
                    scanf("%d", &bstValue);
                    searchBST(bstRoot, bstValue);
                }
                else if (bstChoice == 3)
                {
                    // Clean up memory before exiting
                    freeBST(bstRoot);
                    printf("Returning to Main Menu...\n");
                    break;
                }
                else
                {
                    printf("Invalid choice!\n");
                }
            }
            break;
        }

        case 7:
            printf("Exiting... Happy Coding!\n");
            exit(0);
        

        default:
            printf("Invalid choice! Please select between 1 and 5.\n");
        }
    }

    return 0;
}

