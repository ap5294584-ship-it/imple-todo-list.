#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define TITLE_LENGTH 100

struct Task {
    char title[TITLE_LENGTH];
    int done;
};

struct Task tasks[MAX_TASKS];
int taskCount = 0;

void readLine(char *text, int size) {
    if (fgets(text, size, stdin) != NULL) {
        size_t length = strlen(text);
        if (length > 0 && text[length - 1] == '\n') {
            text[length - 1] = '\0';
        }
    }
}

int readNumber(void) {
    char text[20];
    readLine(text, sizeof(text));
    return atoi(text);
}

void showMenu(void) {
    printf("\n===== MY TODO LIST =====\n");
    printf("1. Show tasks\n");
    printf("2. Add task\n");
    printf("3. Mark task as done\n");
    printf("4. Delete task\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

void showTasks(void) {
    if (taskCount == 0) {
        printf("No tasks yet.\n");
        return;
    }

    for (int i = 0; i < taskCount; i++) {
        char mark = tasks[i].done ? 'x' : ' ';
        printf("%d. [%c] %s\n", i + 1, mark, tasks[i].title);
    }
}

void addTask(void) {
    char title[TITLE_LENGTH];

    if (taskCount >= MAX_TASKS) {
        printf("Task list is full.\n");
        return;
    }

    printf("Enter task: ");
    readLine(title, sizeof(title));

    if (strlen(title) == 0) {
        printf("Task cannot be empty.\n");
        return;
    }

    strcpy(tasks[taskCount].title, title);
    tasks[taskCount].done = 0;
    taskCount++;
    printf("Task added.\n");
}

void markTaskDone(void) {
    int number;

    showTasks();
    if (taskCount == 0) {
        return;
    }

    printf("Enter task number to mark as done: ");
    number = readNumber();

    if (number < 1 || number > taskCount) {
        printf("Invalid task number.\n");
        return;
    }

    tasks[number - 1].done = 1;
    printf("Task marked as done.\n");
}

void deleteTask(void) {
    int number;

    showTasks();
    if (taskCount == 0) {
        return;
    }

    printf("Enter task number to delete: ");
    number = readNumber();

    if (number < 1 || number > taskCount) {
        printf("Invalid task number.\n");
        return;
    }

    for (int i = number - 1; i < taskCount - 1; i++) {
        tasks[i] = tasks[i + 1];
    }
    taskCount--;
    printf("Task deleted.\n");
}

int main(void) {
    int choice;

    while (1) {
        showMenu();
        choice = readNumber();

        if (choice == 1) {
            showTasks();
        } else if (choice == 2) {
            addTask();
        } else if (choice == 3) {
            markTaskDone();
        } else if (choice == 4) {
            deleteTask();
        } else if (choice == 5) {
            printf("Bye!\n");
            break;
        } else {
            printf("Wrong choice, try again.\n");
        }
    }

    return 0;
}
