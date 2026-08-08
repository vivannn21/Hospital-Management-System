#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

/* ---------- Patient Structure ---------- */

typedef struct Patient
{
    int id;
    char name[30];
    int age;
    char disease[40];
    char status[20];
} Patient;

/* ---------- Stack ---------- */

Patient stack[MAX];
int top = -1;

int push(Patient p)
{
    if (top == MAX - 1)
    {
        printf("Stack Overflow!\n");
        return 0;
    }

    stack[++top] = p;
    printf("Patient %d pushed into registration stack.\n", p.id);
    return 1;
}

int pop(Patient *p)
{
    if (top == -1)
    {
        printf("Stack Underflow! No patient available.\n");
        return 0;
    }

    *p = stack[top--];

    printf("Patient %d (%s) removed from registration stack.\n",
           p->id, p->name);

    return 1;
}

/* ---------- Queue ---------- */

Patient queue[MAX];
int front = -1, rear = -1;

int enqueue(Patient p)
{
    if (rear == MAX - 1)
    {
        printf("Queue Overflow!\n");
        return 0;
    }

    if (front == -1)
        front = 0;

    queue[++rear] = p;

    printf("Patient %d (%s) added to waiting queue.\n",
           p.id, p.name);

    return 1;
}

int dequeue(Patient *p)
{
    if (front == -1 || front > rear)
    {
        printf("Queue is empty! No patient waiting.\n");
        return 0;
    }

    *p = queue[front++];

    printf("Patient %d (%s) called for consultation.\n",
           p->id, p->name);

    if (front > rear)
    {
        front = -1;
        rear = -1;
    }

    return 1;
}

/* ---------- Singly Linked List ---------- */

typedef struct Node
{
    Patient patient;
    struct Node *next;
} Node;

Node *head = NULL;

/* SLA-1: insertAtEnd() */

int insertAtEnd(Patient p)
{
    Node *newNode = (Node *)malloc(sizeof(Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return 0;
    }

    newNode->patient = p;
    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        Node *temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    printf("Patient %d added to master patient list.\n", p.id);
    return 1;
}

/* SLA-3: searchPatient() */

Node *searchPatient(int id)
{
    Node *temp = head;

    while (temp != NULL)
    {
        if (temp->patient.id == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

/* SLA-3: updateStatus() */

int updateStatus(int id, char newStatus[])
{
    Node *patient = searchPatient(id);

    if (patient == NULL)
    {
        printf("Patient ID %d not found.\n", id);
        return 0;
    }

    strcpy(patient->patient.status, newStatus);

    printf("Patient %d status updated to: %s\n",
           id, newStatus);

    return 1;
}

/* ---------- Display Patient ---------- */

void displayPatient(Patient p)
{
    printf("\nPatient ID : %d", p.id);
    printf("\nName       : %s", p.name);
    printf("\nAge        : %d", p.age);
    printf("\nDisease    : %s", p.disease);
    printf("\nStatus     : %s\n", p.status);
}

/* ---------- Display All Patients ---------- */

void displayPatients()
{
    Node *temp = head;

    if (temp == NULL)
    {
        printf("No patient records available.\n");
        return;
    }

    printf("\n===== Patient Records =====\n");

    while (temp != NULL)
    {
        displayPatient(temp->patient);
        temp = temp->next;
    }
}

/* ---------- Main Program ---------- */

int main()
{
    Patient p1 = {101, "Rahul", 25, "Fever", "Registered"};
    Patient p2 = {102, "Aisha", 31, "Migraine", "Registered"};
    Patient p3 = {103, "Karan", 40, "Diabetes", "Registered"};

    int choice, id;
    char status[20];
    Patient temp;

    printf("=====================================\n");
    printf("     HOSPITAL MANAGEMENT SYSTEM\n");
    printf("=====================================\n");

    /* Adding patients */

    push(p1);
    enqueue(p1);
    insertAtEnd(p1);

    push(p2);
    enqueue(p2);
    insertAtEnd(p2);

    push(p3);
    enqueue(p3);
    insertAtEnd(p3);

    do
    {
        printf("\n========== HMS MENU ==========\n");
        printf("1. Display Patients\n");
        printf("2. Search Patient\n");
        printf("3. Update Patient Status\n");
        printf("4. Serve Next Patient\n");
        printf("5. Remove Recently Registered Patient\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            displayPatients();
            break;

        case 2:
            printf("Enter Patient ID: ");
            scanf("%d", &id);

            Node *found = searchPatient(id);

            if (found != NULL)
                displayPatient(found->patient);
            else
                printf("Patient ID %d not found.\n", id);

            break;

        case 3:
            printf("Enter Patient ID: ");
            scanf("%d", &id);

            printf("Enter new status: ");
            scanf("%s", status);

            updateStatus(id, status);
            break;

        case 4:
            dequeue(&temp);
            break;

        case 5:
            pop(&temp);
            break;

        case 6:
            printf("\nExiting Hospital Management System...\n");
            break;

        default:
            printf("Invalid choice!\n");
        }

    } while (choice != 6);

    /* Free linked list memory */

    Node *tempNode;

    while (head != NULL)
    {
        tempNode = head;
        head = head->next;
        free(tempNode);
    }

    printf("Memory released successfully.\n");

    return 0;
}