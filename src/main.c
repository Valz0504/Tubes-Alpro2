#include "main.h"
#include "adt/mesin-abstrak/config.h"

LinkedListSubgroddit listSubgrodit;
LinkedListPost listPost;

int currentMaxSubgroditID = 0;
int currentMaxPostID = 0;

int main() {
  listSubgrodit = LinkedListSubgrodit_create();
  listPost = LinkedListPost_create();

    while (1) 
    {
        printf(">> ");
        inputCommand();
    }
    return 0;
}
