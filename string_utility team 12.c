#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Function declarations */
void reverseString(char str[], char rev[]);
void checkPalindrome(char str[]);
int countVowels(char str[]);

int main(void) {
    char str[100], rev[100];
    int choice;

    do {
        printf("\n=== STRING UTILITY ===\n");
        printf("1. Reverse a string\n");
        printf("2. Check palindrome\n");
        printf("3. Count vowels\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            return 1;
        }
        getchar(); /* Clears the Enter key left behind by scanf */

        if (choice >= 1 && choice <= 3) {
            printf("Enter a string: ");
            if (fgets(str, sizeof(str), stdin) == NULL) {
                printf("Input error.\n");
                return 1;
            }
            str[strcspn(str, "\n")] = '\0'; /* Remove newline */
        }

        switch (choice) {
            case 1:
                reverseString(str, rev);
                printf("Reversed string: %s\n", rev);
                break;

            case 2:
                checkPalindrome(str);
                break;

            case 3:
                printf("Number of vowels: %d\n", countVowels(str));
                break;

            case 4:
                printf("Exiting program. Thank you!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 4);

    return 0;
}

/* 1. Reverse using strlen() and strncat() */
void reverseString(char str[], char rev[]) {
    int len = (int)strlen(str);
    int i;

    strcpy(rev, ""); /* Initialize rev as an empty string */

    for (i = len - 1; i >= 0; i--) {
        /* Append one character from the end of str onto rev */
        strncat(rev, &str[i], 1);
    }
}

/* 2. Palindrome using strcpy(), tolower(), and strcmp() */
void checkPalindrome(char str[]) {
    char copy[100], rev[100];
    int i;

    strcpy(copy, str); /* Copy original string */

    /* Convert copy to lowercase */
    for (i = 0; copy[i] != '\0'; i++) {
        copy[i] = (char)tolower((unsigned char)copy[i]);
    }

    reverseString(copy, rev);

    /* strcmp() returns 0 when strings are identical */
    if (strcmp(copy, rev) == 0) {
        printf("\"%s\" is a palindrome.\n", str);
    } else {
        printf("\"%s\" is not a palindrome.\n", str);
    }
}

/* 3. Count vowels using strlen() and strchr() */
int countVowels(char str[]) {
    int i, count = 0;
    int len = (int)strlen(str);
    char vowels[] = "aeiouAEIOU";

    for (i = 0; i < len; i++) {
        /* strchr() searches for str[i] in the vowels string */
        if (strchr(vowels, str[i]) != NULL) {
            count++;
        }
    }

    return count;
}
