#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

/* Return 1 for a line, 0 for end of input, and -1 for an overlong line. */
static int read_line(char *buffer, size_t capacity)
{
    size_t length = 0;
    int ch;
    int overflow = 0;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (length + 1 < capacity)
            buffer[length++] = (char)ch;
        else
            overflow = 1;
    }
    if (ch == EOF && length == 0 && !overflow)
        return 0;
    if (length > 0 && buffer[length - 1] == '\r')
        --length;
    buffer[length] = '\0';
    return overflow ? -1 : 1;
}

/* Reverse a string by swapping characters from both ends. */
static void reverse_string(char *text)
{
    size_t length = strlen(text);
    for (size_t i = 0; i < length / 2; ++i) {
        char temp = text[i];
        text[i] = text[length - 1 - i];
        text[length - 1 - i] = temp;
    }
}

/* Compare letters without considering case. Spaces and punctuation count. */
static int is_palindrome(const char *text)
{
    size_t length = strlen(text);
    for (size_t i = 0; i < length / 2; ++i) {
        if (tolower((unsigned char)text[i]) !=
            tolower((unsigned char)text[length - 1 - i]))
            return 0;
    }
    return 1;
}

/* Count English vowels in either case. */
static int count_vowels(const char *text)
{
    int count = 0;
    for (size_t i = 0; text[i] != '\0'; ++i) {
        int ch = tolower((unsigned char)text[i]);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u')
            ++count;
    }
    return count;
}

int main(void)
{
    char choice[32];
    char text[MAX_LENGTH];
    int status;

    for (;;) {
        puts("\n===== STRING PROCESSING UTILITY =====");
        puts("1. Reverse a string");
        puts("2. Check palindrome");
        puts("3. Count vowels");
        puts("4. Exit");
        printf("Enter your choice: ");
        fflush(stdout);
        status = read_line(choice, sizeof(choice));
        if (status == 0)
            break;
        if (status < 0 || (strcmp(choice, "1") != 0 &&
            strcmp(choice, "2") != 0 && strcmp(choice, "3") != 0 &&
            strcmp(choice, "4") != 0)) {
            puts("Invalid choice. Try again.");
            continue;
        }
        if (strcmp(choice, "4") == 0) {
            puts("Thank you!");
            break;
        }

        printf("Enter a string: ");
        fflush(stdout);
        status = read_line(text, sizeof(text));
        if (status == 0)
            break;
        if (status < 0) {
            puts("Input too long. Maximum length is 255 bytes.");
            continue;
        }
        if (text[0] == '\0') {
            puts("Please enter a non-empty string.");
            continue;
        }

        switch (choice[0]) {
            case '1':
                reverse_string(text);
                printf("Reversed string: %s\n", text);
                break;
            case '2':
                printf("Palindrome: %s\n", is_palindrome(text) ? "Yes" : "No");
                break;
            case '3':
                printf("Vowel count: %d\n", count_vowels(text));
                break;
        }
    }
    return 0;
}
