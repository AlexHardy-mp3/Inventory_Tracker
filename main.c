#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

struct item

{
    struct item *pnextitem;
    unsigned int partnumber;
    unsigned int quantity_on_hand;
    unsigned int reorder_threshold;
    char name[20];
};
struct item *head = NULL;

struct item *create_node(char *name, int partnumber, int quantity_on_hand, int reorder_threshold) {

    struct item *temp;
    // Allocate memory
    temp = (struct item *)malloc(sizeof(struct item));
    if (temp == NULL)
        return NULL;
    strncpy(temp->name, name, sizeof(temp->name) - 1);
    temp->partnumber = partnumber;
    temp->quantity_on_hand = quantity_on_hand;
    temp->reorder_threshold = reorder_threshold;
    temp->pnextitem = NULL;

    return temp;
}

void print_list(struct item *head)
{
struct item *current_node = head;
    if (current_node == NULL) {
        printf("End of list");
        return;
    }
    while (current_node != NULL)
        {
        printf("Name: %s\n" , current_node->name);
        printf("Part Number: %d\n", current_node->partnumber);
        printf("Quantity: %d\n", current_node->quantity_on_hand);
        printf("Reorder Threshold: %d\n", current_node->reorder_threshold);
        printf("-------------------------- \n");
        current_node = current_node->pnextitem;
        }

}

int main(void) {
    char c[20];
    int choice;
    int x;
    int y;
    int z;

    bool valid = false;
    bool add_item = false;

    head = create_node("brick", 50, 20, 4);
    while (true) {
        printf("What action would you like to complete? (1) to add item, (2) to print list, (3) Exit \n");
        scanf(" %d", &choice);
        switch (choice) {
            case 1:
                while (!valid) {
                    char n;
                    printf("Add Item to list? (Y/N) \n");
                    scanf(" %c", &n);
                    if (n == 'Y' || n == 'y') {
                        valid = true;
                        add_item = true;
                    }
                    else if (n == 'N' || n == 'n') {
                        valid = true;
                        return 0;
                    }
                    else {
                        printf("Invalid Input\n");
                    }
                }
                if (add_item == true) {
                    printf("enter new item name and values: Name, PartNum, Quantity, reorderThreshold \n");
                    scanf("%s %d %d %d",c, &x, &y, &z);
                    printf("New item %s has been added to list \n", c);
                    head->pnextitem = create_node(c, x, y, z);
                }
                break;
            case 2:
                print_list(head);
                break;
            case 3:
                return 0;

            default:
                printf("Invalid Input\n");
                break;
        }
    }
}