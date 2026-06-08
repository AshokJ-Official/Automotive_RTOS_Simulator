#include <stdio.h>
#include "../include/task.h"

int main()
{
    TCB tasks[MAX_TASKS];
    int taskCount = 0;
    int choice;

    do
    {
        printf("\n===== MINI RTOS TASK MANAGER =====\n");
        printf("1. Create Task\n");
        printf("2. Display Tasks\n");
        printf("3. Exit\n");
        printf("Enter Choice: ");

        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                createTask(tasks, &taskCount);
                break;

            case 2:
                displayTasks(tasks, taskCount);
                break;

            case 3:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while(choice != 3);

    return 0;
}