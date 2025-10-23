#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <argon2.h>

// --- Constants for Argon2 Hashing ---
#define HASHLEN 32       // Length of the hash in bytes
#define SALTLEN 16       // Length of the salt in bytes
#define PWD_MAX_LEN 128  // Maximum password length to read

// --- Function to check password strength ---
void check_password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0;
    int has_lower = 0;
    int has_digit = 0;
    int has_special = 0;
    int score = 0;

    // 1. Check length
    if (length >= 8) {
        score++;
    }
    if (length >= 12) {
        score++;
    }

    // 2. Check for character types
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (ispunct(password[i]) || isspace(password[i])) has_special = 1;
    }

    score += has_upper + has_lower + has_digit + has_special;

    // 3. Display the result
    printf("\n--- Password Strength Check Result ---\n");
    printf("Length: %d characters\n", length);
    printf("Contains uppercase: %s\n", has_upper ? "Yes" : "No");
    printf("Contains lowercase: %s\n", has_lower ? "Yes" : "No");
    printf("Contains digits: %s\n", has_digit ? "Yes" : "No");
    printf("Contains special characters: %s\n", has_special ? "Yes" : "No");

    printf("\nComplexity Score: %d/6\n", score);
    if (score >= 5) {
        printf("Verdict: Strong Password \n");
    } else if (score >= 3) {
        printf("Verdict: Medium Password\n");
    } else {
        printf("Verdict: Weak Password\n");
    }
}

// --- Function to hash the password with Argon2 ---
void hash_password(const char *password) {
    // Allocate memory for the salt (a random string to make each hash unique)
    uint8_t salt[SALTLEN];
    FILE *urandom = fopen("/dev/urandom", "r");
    if (!urandom || fread(salt, 1, SALTLEN, urandom) != SALTLEN) {
        fprintf(stderr, "Error generating salt.\n");
        if(urandom) fclose(urandom);
        return;
    }
    if(urandom) fclose(urandom);

    // Allocate memory for the hash result and the encoded string
    uint8_t hash[HASHLEN];
    // The encoded string length is larger than the raw hash
    char encoded_hash[ARGON2_ENCODEDLEN];

    // Argon2 parameters
    uint32_t t_cost = 2;      // Number of iterations
    uint32_t m_cost = (1 << 16); // 65536 KB (64MB) of memory to use
    uint32_t parallelism = 1; // Number of threads

    printf("\n--- Generating Hash (Argon2) ---\n");
    printf("Generating hash... (this may take a few seconds)\n");

    // The main hashing function
    int result = argon2i_hash_raw(
        t_cost, m_cost, parallelism,
        password, strlen(password),
        salt, SALTLEN,
        hash, HASHLEN
    );

    if (result != ARGON2_OK) {
        fprintf(stderr, "Error during hashing: %s\n", argon2_error_message(result));
        return;
    }

    // Encode the hash and salt into a single string for storage
    result = argon2_encodedlen(t_cost, m_cost, parallelism, SALTLEN, HASHLEN, Argon2_i);
    char *encoded_output = malloc(result);
     if (!encoded_output) {
        fprintf(stderr, "Error allocating memory for the encoded hash.\n");
        return;
    }

    result = encode_string(encoded_output, result,
        argon2i_type, ARGON2_VERSION_NUMBER,
        t_cost, m_cost, parallelism,
        salt, SALTLEN,
        hash, HASHLEN
    );

    if (result != ARGON2_OK) {
        fprintf(stderr, "Error encoding the hash: %s\n", argon2_error_message(result));
        free(encoded_output);
        return;
    }

    printf("\n Hash generated successfully!\n");
    printf("This string can be safely stored in a database:\n%s\n", encoded_output);

    free(encoded_output);
}


int main() {
    char password[PWD_MAX_LEN];
    int choice = 0;

    printf("Enter your password (max %d characters): ", PWD_MAX_LEN - 1);
    // Securely read the password to prevent buffer overflow
    if (fgets(password, sizeof(password), stdin) == NULL) {
        fprintf(stderr, "Error reading password.\n");
        return 1;
    }
    // Remove the newline character from the end of the string read by fgets
    password[strcspn(password, "\n")] = 0;

    if (strlen(password) == 0) {
        printf("No password entered. Exiting.\n");
        return 1;
    }

    printf("\nWhat would you like to do?\n");
    printf("1. Check password strength\n");
    printf("2. Generate a secure hash for the password\n");
    printf("Enter your choice (1 or 2): ");

    if (scanf("%d", &choice) != 1) {
         fprintf(stderr, "Invalid option.\n");
         return 1;
    }


    switch (choice) {
        case 1:
            check_password_strength(password);
            break;
        case 2:
            hash_password(password);
            break;
        default:
            printf("Invalid option. Please choose 1 or 2.\n");
            break;
    }

    return 0;
}
