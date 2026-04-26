#include <stdio.h>
#include <string.h>
#include <ctype.h>

int pymod(int a, int b) {
    return ((a % b) + b) % b;
}
int main() {
    int reflector[26] = {24, 17, 20, 7, 16, 18, 11, 3, 15, 23, 13, 6, 14, 10, 12, 8, 4, 1, 5, 25, 2, 22, 21, 9, 0, 19};
    int rotor_shift[26] = {20, 1, 7, 18, 24, 3, 14, 9, 12, 22, 16, 5, 25, 11, 4, 0, 15, 10, 23, 13, 8, 2, 6, 19, 17, 21};
    int rotor_shift_reversed[26] = {15, 1, 21, 5, 14, 11, 22, 2, 20, 7, 17, 13, 8, 19, 6, 16, 10, 24, 3, 23, 0, 25, 9, 18, 4, 12};
    int rotor1_offset = 0;
    int rotor2_offset = 0;
    int rotor3_offset = 0;
    char plaintext[1024];
    char ciphertext[1024];
    int out_idx = 0;
    printf("Enter your message: ");
    if (fgets(plaintext, sizeof(plaintext), stdin) == NULL) {
        return 1;
    }
    for (int i = 0; plaintext[i] != '\0'; i++) {
        if (plaintext[i] == '\n') {
            break;
        }

        if (!isalpha(plaintext[i])) {
            continue;
        }

        char letter = toupper(plaintext[i]);

        int input_pin = letter - 'A';

        int rotor1_output = rotor_shift[pymod(input_pin + rotor1_offset, 26)];
        int rotor2_output = rotor_shift[pymod(pymod(rotor1_output - rotor1_offset, 26) + rotor2_offset, 26)];
        int rotor3_output = rotor_shift[pymod(pymod(rotor2_output - rotor2_offset, 26) + rotor3_offset, 26)];

        int reflected = reflector[pymod(rotor3_output - rotor3_offset, 26)];

        int reflected_into_rotor3 = rotor_shift_reversed[pymod(reflected + rotor3_offset, 26)];
        int reflected_into_rotor2 = rotor_shift_reversed[pymod(pymod(reflected_into_rotor3 - rotor3_offset, 26) + rotor2_offset, 26)];
        int reflected_into_rotor1 = rotor_shift_reversed[pymod(pymod(reflected_into_rotor2 - rotor2_offset, 26) + rotor1_offset, 26)];
        char reversed_output = 'A' + pymod(reflected_into_rotor1 - rotor1_offset, 26);
        ciphertext[out_idx++] = reversed_output;
        rotor1_offset++;
        if (rotor1_offset == 26) {
            rotor2_offset++;
            rotor1_offset = 0;
        }
        if (rotor2_offset == 26) {
            rotor2_offset = 0;
            rotor3_offset++;
        }
    }
    ciphertext[out_idx] = '\0';
    printf("%s\n", ciphertext);
    return 0;
}
