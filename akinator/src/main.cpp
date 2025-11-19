#include "akinator.h"
#include "list.h"

//--------------------------------------------------------------------------------

/*
    PascalCase
    camelCase
    snake_case
*/

int main ()
{
    MyAllocContext_t AllocContext = {};

    TreeContext_t TreeContext = {.MyAllocContext = &AllocContext};
    
    do {

    if (AkinatorStart (&TreeContext)) {
        break;
    }
    
    if (UserInteraction (&TreeContext)) {
        break;
    }

    } while (0);

    TreeDestroy (&TreeContext);

    return 0;
}