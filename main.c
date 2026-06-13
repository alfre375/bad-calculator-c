#include <stdlib.h>
#include <stdio.h>
#include <openssl/rand.h>

int contains(char c, char arr[]) {
    for (int i = 0; arr[i] != 0x00; i++) {
        if (arr[i] == c) {
            return 1;
        }
    }
    return 0;
}

void addChar(char *s, char c) {

  	// Move pointer to the end
    while (*s++);
  
    // Append the new character
    *(s - 1) = c;
  
    // Add null terminator to mark new end
    *s = '\0';
}

int main(int argc, char *argv[]) {
    printf("Exit with \\\n");
    while (1) {
        printf("> ");
        char in[100];
        fgets(in, sizeof(in), stdin);
        char val1c[100] = "";
        char val2c[100] = "";
        int operand = 0;
        int fail = 0;
        for (int i = 0; i < 99; i++) {
            char current = in[i];
            if (contains(current, "0123456789")) {
                //printf("it's a number (%c)\n", current);
                if (operand) {
                    addChar(val2c, current);
                } else {
                    addChar(val1c, current);
                }
            } else if (current == ' ') {
                continue;
            } else if (current == '\n') {
                continue;
            } else if (current == 0x00) {
                break;
            } else if (current == '+') {
                if (operand) {
                    printf("One at a time please :3\n");
                    fail = 1;
                    break;
                }
                operand = 1;
            } else if (current == '-') {
                if (operand) {
                    printf("One at a time please :3\n");
                    fail = 1;
                    break;
                }
                operand = 2;
            } else if (current == '\\') {
                return 0;
            } else {
                //printf("val: %c\n", current);
                printf("That's too hard. Please give something easier.\n");
                fail = 1;
                break;
            }
        }

        if (fail == 0) {
            if (operand == 0) {
                operand = 1;
            }
            int val1int = atoi(val1c);
            int val2int = atoi(val2c);

            //printf("v1c: %s, v2c: %s, v1i: %d, v2i: %d\n", val1c, val2c, val1int, val2int);
            
            signed int output = 0;

            if (operand == 1) {
                output = val1int + val2int;
            } else if (operand == 2) {
                output = val1int - val2int;
            }

            unsigned char byte;

            RAND_bytes(&byte, 1);

            int give_up = 32;
            if (argc >= 2) {
                give_up = atoi(argv[1]);
            }

            if ((int) byte < give_up) {
                printf("I don't wanna deal with this right now.");
                return 0;
            }

            printf("%d I think.\n", output);
        }
    }
    return 0;
}