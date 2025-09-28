#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void oct_to_bin(const char *, char *);
void hex_to_bin(const char *, char *);
void oct_to_hex(const char *, char *);
void to_sign_magnitude(int32_t, char *);
void to_ones_complement(int32_t, char *);
void to_twos_complement(int32_t, char *);

typedef struct {
    char function_name[50];
    char input[100];
    char expected[100];
} TestCase;

int main() {
    FILE *file = fopen("A2_tests.txt", "r");
    if (!file) {
        printf("Could not open test file.\n");
        return 1;
    }

    TestCase test;
    char actual_output[100];
    int passed = 0, total = 0;

    while (fscanf(file, "%s %s %s", test.function_name, test.input, test.expected) == 3) {
        memset(actual_output, 0, sizeof(actual_output));

        if (strcmp(test.function_name, "oct_to_bin") == 0) {
            oct_to_bin(test.input, actual_output);
        } else if (strcmp(test.function_name, "oct_to_hex") == 0) {
            oct_to_hex(test.input, actual_output);
        } else if (strcmp(test.function_name, "hex_to_bin") == 0) {
            hex_to_bin(test.input, actual_output);
        } else if (strcmp(test.function_name, "to_sign_magnitude") == 0) {
            int n = atoi(test.input);
            to_sign_magnitude(n, actual_output);
        } else if (strcmp(test.function_name, "to_ones_complement") == 0) {
            int n = atoi(test.input);
            to_ones_complement(n, actual_output);
        } else if (strcmp(test.function_name, "to_twos_complement") == 0) {
            int n = atoi(test.input);
            to_twos_complement(n, actual_output);
        } else {
            printf("Unknown function: %s\n", test.function_name);
            continue;
        }

        printf("Test %d: %s(\"%s\") → Expected: \"%s\", Got: \"%s\" [%s]\n",
               total + 1, test.function_name, test.input,
               test.expected, actual_output,
               strcmp(actual_output, test.expected) == 0 ? "PASS" : "FAIL");

        if (strcmp(actual_output, test.expected) == 0) passed++;
        total++;
    }

    printf("Summary: %d/%d tests passed\n", passed, total);
    fclose(file);
    return 0;
}
