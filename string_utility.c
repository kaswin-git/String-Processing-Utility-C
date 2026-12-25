#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Function declarations */
void reverseString(char str[], char rev[]);
void checkPalindrome(char str[]);
int countVowels(char str[]);

int main() {
    char str[100], rev[100];
    int choice;

    do {
        printf("\n=== STRING UTILITY ===\n");
        printf("1. Reverse a string\n");
        printf("2. Check palindrome\n");
        printf("3. Count vowels\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); /* Clears the Enter key left behind by scanf */

        if (choice >= 1 && choice <= 3) {
            printf("Enter a string: ");
            fgets(str, sizeof(str), stdin);
            str[strcspn(str, "\n")] = '\0'; /* String function to remove newline */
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
    int len = strlen(str); /* Finds length of string */
    int i;

    strcpy(rev, ""); /* Initializes rev as an empty string */

    for (i = len - 1; i >= 0; i--) {
        /* Appends 1 character from the end of str onto rev */
        strncat(rev, &str[i], 1);
    }
}

/* 2. Palindrome using strcpy(), tolower(), and strcmp() */
void checkPalindrome(char str[]) {
    char copy[100], rev[100];
    int i;

    strcpy(copy, str); /* Copies original string so we don't change it */

    /* Convert copy to lowercase so "Madam" and "madam" match */
    for (i = 0; copy[i] != '\0'; i++) {
        copy[i] = tolower((unsigned char)copy[i]);
    }

    reverseString(copy, rev);

    /* Compares both strings; 0 means they are identical */
    if (strcmp(copy, rev) == 0) {
        printf("\"%s\" is a palindrome.\n", str);
    } else {
        printf("\"%s\" is not a palindrome.\n", str);
    }
}

/* 3. Count vowels using strlen() and strchr() */
int countVowels(char str[]) {
    int i, count = 0;
    int len = strlen(str);
    char vowels[] = "aeiouAEIOU";

    for (i = 0; i < len; i++) {
        /* strchr searches for str[i] inside the vowels string */
        if (strchr(vowels, str[i]) != NULL) {
            count++;
        }
    }
    return count;
}
