#include "main.h"
#include "adt/mesin-abstrak/config.h"

LinkedListSubgroddit listSubgrodit;
LinkedListPost listPost;

int currentMaxSubgroditID = 0;
int currentMaxPostID = 0;

int main() {
    system("clear"); // biar rapi aja sih, hehehe
    while (1) 
    {
        printf(">> ");
        inputCommand();
    }
    return 0;
}
