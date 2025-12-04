#include "main.h"
#include "adt/mesin-abstrak/config.h"

int main() {
    system("clear"); // biar rapi aja sih, hehehe
    initLoad();
    while (1) 
    {
        printf("\n");
        printf(">> ");
        inputCommand();
        printf("\n");
    }
    return 0;
}
