#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

void push(struct node *top, int data)
{
    struct node *newnode;

    newnode = (struct node *)malloc(sizeof(struct node));
    newnode->data = data;
    newnode->next = top->next;
    top->next = newnode;
}

int pop(struct node *top)
{
    struct node *temp;
    int data;

    if (top->next == NULL)
        return -1;

    temp = top->next;
    data = temp->data;
    top->next = temp->next;

    free(temp);

    return data;
}

void print_stack(struct node *top)
{
    struct node *temp = top->next;

    printf("Stack: ");

    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

int main(void)
{
    struct node top;
    int data;

    top.next = NULL;

    printf("Enter numbers: ");

    while (scanf("%d", &data) == 1) {
        if (data <= 0)
            break;

        push(&top, data);
    }

    print_stack(&top);

    while (top.next != NULL)
        pop(&top);

    return 0;
}
