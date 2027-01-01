#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char **argv)
{
    //
    // Only works in when passed 2 argument
    // ./chip8 <rom_file>
    //
    switch (argc) {
        case 2:
            printf("Loading rom file %s\n", argv[1]);
            break;

        default:
            printf("Usage: %s <path/to/rom>\n", argv[0]);
            exit(EXIT_FAILURE);
    }
    
    exit(EXIT_SUCCESS);
}
