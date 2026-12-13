#include <stdio.h>

int main()
{
    unsigned N;
    scanf("%u", &N);

    unsigned char byte, bytes[100];
    for (int i = 0; i < N; i++) {
        scanf("%x", &bytes[i]);
    }

    int valid = 1, i = 0, bytesToFollow;
    while (i < N && valid) {
        bytesToFollow = 0;
        byte = bytes[i];
        if ((byte & 0x80) == 0x00) {
            bytesToFollow = 0;
        } else if ((byte & 0xE0) == 0xC0) {
            bytesToFollow = 1;
        } else if ((byte & 0xF0) == 0xE0) {
            bytesToFollow = 2;
        } else if ((byte & 0xF8) == 0xF0) {
            bytesToFollow = 3;
        } else {
            valid = 0;
            break;
        }

        for (int j = 1; j <= bytesToFollow; j++) {
            i++;
            if (i >= N) {
                valid = 0;
                break;
            }
            if ((bytes[i] & 0xC0) != 0x80) {
                valid = 0;
                break;
            }
        }

        i++;
    }

    if (valid) {
        printf("VALID\n");
    } else {
        printf("INVALID\n");
    }

    return 0;
}