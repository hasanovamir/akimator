#include "tree.h"

//--------------------------------------------------------------------------------

int main (void)
{
    TreeContext_t TreeContext = {};

    TreeInit (&TreeContext);

    UserInteraction (&TreeContext);
}