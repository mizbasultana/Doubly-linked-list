#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    char station[30];
    struct node *prev, *next;
};

struct node *head = NULL;

struct node *createNode(char name[]) {
    struct node *n = malloc(sizeof(struct node));

    if (n == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    strcpy(n->station, name);
    n->prev = n->next = NULL;
    return n;
}

void insertEnd(char name[]) {
    struct node *n = createNode(name), *t;

    if (head == NULL) {
        head = n;
        return;
    }

    t = head;
    while (t->next != NULL)
        t = t->next;

    t->next = n;
    n->prev = t;
}

void insertAfter(char key[], char name[]) {
    struct node *t = head, *n;

    while (t != NULL && strcmp(t->station, key) != 0)
        t = t->next;

    if (t == NULL) {
        printf("Station not found\n");
        return;
    }

    n = createNode(name);
    n->next = t->next;
    n->prev = t;

    if (t->next != NULL)
        t->next->prev = n;

    t->next = n;
    printf("Station inserted\n");
}

void deleteStation(char key[]) {
    struct node *t = head;

    while (t != NULL && strcmp(t->station, key) != 0)
        t = t->next;

    if (t == NULL) {
        printf("Station not found\n");
        return;
    }

    if (t->prev != NULL)
        t->prev->next = t->next;
    else
        head = t->next;

    if (t->next != NULL)
        t->next->prev = t->prev;

    free(t);
    printf("Station deleted\n");
}

void displayForward(void) {
    struct node *t = head;

    if (t == NULL) {
        printf("List is empty\n");
        return;
    }

    printf("Forward: ");
    while (t != NULL) {
        printf("%s ", t->station);
        t = t->next;
    }
    printf("\n");
}

void displayBackward(void) {
    struct node *t = head;

    if (t == NULL) {
        printf("List is empty\n");
        return;
    }

    while (t->next != NULL)
        t = t->next;

    printf("Backward: ");
    while (t != NULL) {
        printf("%s ", t->station);
        t = t->prev;
    }
    printf("\n");
}

void freeList(void) {
    struct node *t;

    while (head != NULL) {
        t = head;
        head = head->next;
        free(t);
    }
}

int main(void) {
    int ch;
    char name[30], key[30];

    insertEnd("Majestic");
    insertEnd("CubbonPark");
    insertEnd("MGroad");

    do {
        printf("\n1.Insert after 2.Delete");
        printf("\n3.Forward 4.Backward");
        printf("\n5.Exit\nChoice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                printf("Insert after station: ");
                scanf("%29s", key);
                printf("New station name: ");
                scanf("%29s", name);
                insertAfter(key, name);
                break;

            case 2:
                printf("Station to delete: ");
                scanf("%29s", key);
                deleteStation(key);
                break;

            case 3:
                displayForward();
                break;

            case 4:
                displayBackward();
                break;

            case 5:
                printf("Exiting...\n");
                freeList();
                break;

            default:
                printf("Invalid choice\n");
        }
    } while (ch != 5);

    return 0;
}