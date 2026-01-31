#include "global.h"
FILE *input, *output, *err;

int main(void)
{
    if ((output = fopen("output.txt", "w")) == NULL) {
        fprintf(stderr, "Cannot create output.txt\n");
        return 1;
    }

    if ((err = fopen("errors.txt", "w")) == NULL) {
        fprintf(stderr, "Cannot create errors.txt\n");
        fclose(output);
        return 1;
    }

    if ((input = freopen("input.txt", "r", stdin)) == NULL) {
        fprintf(err, "Cannot open input.txt - make sure it exists in the working directory\n");
        fclose(output);
        fclose(err);
        return 1;
    }
    
    init();
    parse();  // phase4B: start with prog
    
    fclose(input);
    fclose(err);
    fclose(output);
    return 0;
}
