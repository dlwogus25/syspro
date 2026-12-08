#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

void addq(struct node *head, struct node *tail, int data)
{
    struct node *newnode;
    struct node *temp;

    newnode = (struct node *)malloc(sizeof(struct node));
    newnode->data = data;

    temp = head;

    while (temp->next != tail)
        temp = temp->next;

    newnode->next = tail;
    temp->next = newnode;
}

int delete(struct node *head, struct node *tail)
{
    struct node *temp;
    int data;

    if (head->next == tail)
        return -1;

    temp = head->next;
    data = temp->data;

    head->next = temp->next;

    free(temp);

    return data;
}

void print_queue(struct node *head, struct node *tail)
{
    struct node *temp = head->next;

    printf("Queue: ");

    while (temp != tail) {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

int main(void)
{
    struct node head, tail;
    int data;

    head.next = &tail;
    tail.next = NULL;

    printf("Enter numbers: ");

    while (scanf("%d", &data) == 1) {
        if (data <= 0)
            break;

        addq(&head, &tail, data);
    }

    print_queue(&head, &tail);

    while (head.next != &tail)
        delete(&head, &tail);

    return 0;
}
