#include "tree.h"

//--------------------------------------------------------------------------------


/*
    PascalCase
    camelCase
    snake_case
*/

int main (              void                )
{
    TreeContext_t TreeContext = {};

    AkinatorStart (&TreeContext);

    UserInteraction (&TreeContext);

    WriteTreeToFile (&TreeContext);

    TreeDestroy (&TreeContext);

    return 0;
}