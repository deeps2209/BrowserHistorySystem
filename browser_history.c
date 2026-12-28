#include <stdio.h>
#include <string.h>

#define MAX_HISTORY 100
#define MAX_URL 200

/* Stack structure for storing website URLs */
typedef struct {
    char url[MAX_HISTORY][MAX_URL];
    int top;
} Stack;

Stack backStack, forwardStack;
char currentPage[MAX_URL];
int hasCurrentPage = 0;

/* Initialize a stack */
void initializeStack(Stack *s) {
    s->top = -1;
}

/* Check whether a stack is empty */
int isEmpty(Stack *s) {
    return s->top == -1;
}

/* Check whether a stack is full */
int isFull(Stack *s) {
    return s->top == MAX_HISTORY - 1;
}

/* Push a URL onto the stack */
int push(Stack *s, const char url[]) {
    if (isFull(s)) {
        return 0;
    }
    s->top++;
    strcpy(s->url[s->top], url);
    return 1;
}

/* Pop a URL from the stack */
int pop(Stack *s, char url[]) {
    if (isEmpty(s)) {
        return 0;
    }
    strcpy(url, s->url[s->top]);
    s->top--;
    return 1;
}

/* Remove all entries from a stack */
void clearStack(Stack *s) {
    s->top = -1;
}

/* Visit a new website */
void visitWebsite(void) {
    char newURL[MAX_URL];

    printf("Enter website URL: ");
    if (fgets(newURL, sizeof(newURL), stdin) == NULL) {
        return;
    }
    newURL[strcspn(newURL, "\n")] = '\0';

    if (strlen(newURL) == 0) {
        printf("URL cannot be empty.\n");
        return;
    }

    /* Save the current page before moving to a new page */
    if (hasCurrentPage) {
        if (!push(&backStack, currentPage)) {
            printf("Back history is full. Cannot visit a new page.\n");
            return;
        }
    }

    /* A new visit creates a new path, so forward history is removed */
    clearStack(&forwardStack);
    strcpy(currentPage, newURL);
    hasCurrentPage = 1;
    printf("Website opened: %s\n", currentPage);
}

/* Move to the previously visited website */
void goBack(void) {
    char page[MAX_URL];

    if (isEmpty(&backStack)) {
        printf("No previous page available.\n");
        return;
    }

    /* Save current page for possible Forward navigation */
    if (!push(&forwardStack, currentPage)) {
        printf("Forward history is full. Back operation cancelled.\n");
        return;
    }

    pop(&backStack, page);
    strcpy(currentPage, page);
    printf("Moved Back to: %s\n", currentPage);
}

/* Move to the next website in forward history */
void goForward(void) {
    char page[MAX_URL];

    if (isEmpty(&forwardStack)) {
        printf("No forward page available.\n");
        return;
    }

    /* Save current page so that Back can return to it */
    if (!push(&backStack, currentPage)) {
        printf("Back history is full. Forward operation cancelled.\n");
        return;
    }

    pop(&forwardStack, page);
    strcpy(currentPage, page);
    printf("Moved Forward to: %s\n", currentPage);
}

/* Display current page and both history stacks */
void displayHistory(void) {
    int i;

    printf("\n================ BROWSER HISTORY ================\n");
    if (hasCurrentPage) {
        printf("Current website: %s\n", currentPage);
    } else {
        printf("Current website: No website opened\n");
    }

    printf("\nBack history (top is the nearest previous page):\n");
    if (isEmpty(&backStack)) {
        printf("No previous pages.\n");
    } else {
        for (i = backStack.top; i >= 0; i--) {
            printf("%s\n", backStack.url[i]);
        }
    }

    printf("\nForward history (top is the next page):\n");
    if (isEmpty(&forwardStack)) {
        printf("No forward pages.\n");
    } else {
        for (i = forwardStack.top; i >= 0; i--) {
            printf("%s\n", forwardStack.url[i]);
        }
    }
    printf("=================================================\n");
}

/* Clear Back and Forward history, but keep current page */
void clearHistory(void) {
    clearStack(&backStack);
    clearStack(&forwardStack);
    printf("Browsing history cleared. Current page is unchanged.\n");
}

int main(void) {
    int choice;

    initializeStack(&backStack);
    initializeStack(&forwardStack);
    currentPage[0] = '\0';

    do {
        printf("\n===== WEB BROWSER HISTORY SYSTEM =====\n");
        printf("1. Visit New Website\n");
        printf("2. Back\n");
        printf("3. Forward\n");
        printf("4. Display Current Page and History\n");
        printf("5. Clear Browsing History\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* Clear invalid input from the input buffer */
            }
            printf("Invalid input. Enter a number from 1 to 6.\n");
            continue;
        }

        /* Remove the newline left by scanf */
        getchar();

        switch (choice) {
            case 1:
                visitWebsite();
                break;
            case 2:
                goBack();
                break;
            case 3:
                goForward();
                break;
            case 4:
                displayHistory();
                break;
            case 5:
                clearHistory();
                break;
            case 6:
                printf("Exiting Browser History System.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}
