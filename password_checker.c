#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define GREEN "\033[32m"
#define RED "\033[31m"
#define YELLOW "\033[33m"
#define CYAN "\033[36m"
#define RESET "\033[0m"

int main() {
    char password[256];
    char choice;

    do {
        int upper = 0, lower = 0;
        int digit = 0, special = 0;
        int score = 0;

        printf("\n%s================================\n", CYAN);
        printf("     PASSWORD STRENGTH CHECKER\n");
        printf("================================%s\n", RESET);

        printf("Enter a test password: ");

        if (fgets(password, sizeof(password), stdin) == NULL)
            break;

        if (strchr(password, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            printf("%sInput too long! Try again.%s\n",
                   RED, RESET);
            continue;
        }

        password[strcspn(password, "\n")] = '\0';

        int length = strlen(password);

        if (length == 0) {
            printf("%sEmpty password! Try again.%s\n",
                   RED, RESET);
            continue;
        }

        for (int i = 0; i < length; i++) {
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

        printf("Length: %d\n", length);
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

        if (score == 100 && length >= 12)
            printf("- All five basic checks passed!\n");

        printf("\nCheck another password? (y/n): ");

        if (scanf(" %c", &choice) != 1)
            break;

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

    } while (choice == 'y' || choice == 'Y');

    printf("\n%sThank you for using our checker!%s\n",
           GREEN, RESET);

    return 0;
}
