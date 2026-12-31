#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define GREEN "\033[32m"
#define RED "\033[31m"
#define YELLOW "\033[33m"
#define CYAN "\033[36m"
#define RESET "\033[0m"

#define MAX_PASSWORD_LEN 255

typedef enum {
    LINE_OK,
    LINE_EOF,
    LINE_TOO_LONG,
    LINE_INVALID_NUL
} LineStatus;

static LineStatus read_line(char *buf, size_t size) {
    size_t count = 0;
    int overflow = 0;
    int has_nul = 0;
    int ch = fgetc(stdin);

    if (ch == EOF) {
        return LINE_EOF;
    }

    while (ch != '\n' && ch != EOF) {
        if (ch == '\r') {
            int next = fgetc(stdin);
            if (next == '\n' || next == EOF) {
                break;
            }
            ungetc(next, stdin);
        }

        if (ch == '\0') {
            has_nul = 1;
        } else if (count + 1 < size) {
            buf[count++] = (char)ch;
        } else {
            overflow = 1;
        }

        ch = fgetc(stdin);
    }

    buf[count] = '\0';

    if (overflow) {
        return LINE_TOO_LONG;
    }
    if (has_nul) {
        return LINE_INVALID_NUL;
    }
    return LINE_OK;
}

static int prompt_continue(void) {
    char reply[32];

    while (1) {
        printf("\nCheck another password? (y/n): ");
        fflush(stdout);

        LineStatus status = read_line(reply, sizeof(reply));
        if (status == LINE_EOF) {
            return 0;
        }
        if (status == LINE_TOO_LONG || status == LINE_INVALID_NUL) {
            printf("%sInvalid choice! Please enter 'y' or 'n'.%s\n",
                   RED, RESET);
            continue;
        }

        char *start = reply;
        while (*start != '\0' && isspace((unsigned char)*start)) {
            start++;
        }

        size_t len = strlen(start);
        while (len > 0 && isspace((unsigned char)start[len - 1])) {
            start[--len] = '\0';
        }

        for (size_t i = 0; i < len; i++) {
            start[i] = (char)tolower((unsigned char)start[i]);
        }

        if (strcmp(start, "y") == 0 || strcmp(start, "yes") == 0) {
            return 1;
        }
        if (strcmp(start, "n") == 0 || strcmp(start, "no") == 0) {
            return 0;
        }

        printf("%sInvalid choice! Please enter 'y' or 'n'.%s\n",
               RED, RESET);
    }
}

int main(void) {
    char password[MAX_PASSWORD_LEN + 1];

    while (1) {
        int upper = 0, lower = 0;
        int digit = 0, special = 0;
        int score = 0;

        printf("\n%s================================\n", CYAN);
        printf("     PASSWORD STRENGTH CHECKER\n");
        printf("================================%s\n", RESET);

        printf("Enter a test password: ");
        fflush(stdout);

        LineStatus status = read_line(password, sizeof(password));
        if (status == LINE_EOF) {
            break;
        }
        if (status == LINE_TOO_LONG) {
            printf("%sInput too long (max %d characters)! Try again.%s\n",
                   RED, MAX_PASSWORD_LEN, RESET);
            continue;
        }
        if (status == LINE_INVALID_NUL) {
            printf("%sInvalid null character in password! Try again.%s\n",
                   RED, RESET);
            continue;
        }

        size_t length = strlen(password);

        if (length == 0) {
            printf("%sEmpty password! Try again.%s\n",
                   RED, RESET);
            continue;
        }

        for (size_t i = 0; i < length; i++) {
            unsigned char ch = (unsigned char)password[i];

            if (isupper(ch)) upper++;
            else if (islower(ch)) lower++;
            else if (isdigit(ch)) digit++;
            else if (ispunct(ch)) special++;
        }

        if (length >= 12) score += 20;
        if (upper > 0) score += 20;
        if (lower > 0) score += 20;
        if (digit > 0) score += 20;
        if (special > 0) score += 20;

        printf("\n%s--- SECURITY ANALYSIS ---%s\n",
               CYAN, RESET);

        printf("Length: %zu\n", length);
        printf("Uppercase: %s\n", upper ? "YES" : "NO");
        printf("Lowercase: %s\n", lower ? "YES" : "NO");
        printf("Digits: %s\n", digit ? "YES" : "NO");
        printf("Special characters: %s\n",
               special ? "YES" : "NO");

        printf("\nScore: %d/100\n", score);

        printf("\n%s--- STRENGTH RESULT ---%s\n",
               CYAN, RESET);

        if (length < 8 || score < 40)
            printf("%sVERY WEAK%s\n", RED, RESET);
        else if (score < 60)
            printf("%sWEAK%s\n", RED, RESET);
        else if (score < 80)
            printf("%sMODERATE%s\n", YELLOW, RESET);
        else if (score < 100)
            printf("%sSTRONG%s\n", GREEN, RESET);
        else
            printf("%sVERY STRONG%s\n", GREEN, RESET);

        printf("\n%s--- SUGGESTIONS ---%s\n",
               CYAN, RESET);

        if (length < 12)
            printf("- Use at least 12 characters.\n");

        if (!upper)
            printf("- Include uppercase letters.\n");

        if (!lower)
            printf("- Include lowercase letters.\n");

        if (!digit)
            printf("- Include numbers.\n");

        if (!special)
            printf("- Include special characters.\n");

        if (score == 100)
            printf("- All five basic checks passed!\n");

        if (!prompt_continue()) {
            break;
        }
    }

    printf("\n%sThank you for using our checker!%s\n",
           GREEN, RESET);

    return 0;
}
