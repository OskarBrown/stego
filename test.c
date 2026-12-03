#include <stdio.h>
#include <unistd.h> 
#include <string.h>


int main(int argc, char* argv[]) {
    int opt;
    int string_elementer;
    int valg;
    char* output_filnavn = NULL;
    char* input_filnavn = NULL;
    char* message = NULL;

    while ((opt = getopt(argc, argv, "exi:o:m:h")) != -1) { // -e -x -h er "kontakter" -i -o -m kræver
        if (opt == 'h') {

        }
        switch (opt) {
            case 'e':
                printf("Mode: Embedding\n");
                valg = 1;
                break;
            case 'x':
                printf("Mode: Extraction\n");
                valg = 0;
                break;
            case 'i':
                printf("Input: %s\n", optarg);
                input_filnavn = strdup(optarg);
                break;
            case 'o':
                printf("Output %s\n", optarg);
                output_filnavn = strdup(optarg);
                break;
            case 'm':
                printf("Message %s\n", optarg);
                message = strdup(optarg);
                break;
            case 'h':
                printf("you choose the helpmenu\n");
                break;
            default:
                printf("None of the provided arguments are valid use -h for help!\n");
                return 1;               
        }  
        
        
    
    }

    return 0;

}
