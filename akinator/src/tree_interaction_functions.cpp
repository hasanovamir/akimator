#include "akinator.h"
#include "common_dump.h"
#include "list.h"

//--------------------------------------------------------------------------------

tree_err_t 
UserInteraction (TreeContext_t* TreeContext)
{
    int oper_idx = 0;

    while (true) {
        oper_idx = GetOperationIdx ();

        if (oper_idx == 1) {
            if (GuessWord (TreeContext)) {
                return TREE_ALLOC_ERR;
            }
        }
        else if (oper_idx == 2) {
            DescribeWord (TreeContext);
        }
        else if (oper_idx == 3) {
            CompareWords (TreeContext);
        }
        else if (oper_idx == 4) {
            TreeDump (TreeContext);
        }
        else if (oper_idx == 5) {
            if (WriteTreeToFile (TreeContext)) {
                return TREE_OPEN_FILE_ERR;
            }
            return TREE_SUCCESS;
        }
        else if (oper_idx == 6) {
            return TREE_SUCCESS;
        }
    }
    // скан команды
    // выполнение команды
    // новая команды? / скан новой команды
    // выполение новой команды
    // выход
}

//--------------------------------------------------------------------------------

int 
GetOperationIdx (void)
{
    printf ("Enter index of one of the following commands:\n1: Guessing your word\n2: Description of the word\n3: Compare words\n4: Tree output\n5: Save and Exit\n6: Exit\n");

    int oper_idx = 0;

    while (true) {
        if (scanf ("%d", &oper_idx) == 1) {
            break;
        }

        CleanBuffer ();

        printf ("Enter index of one of the following commands:\n1: Guessing your word\n2: Description of the word\n3: Compare words\n4: Tree output\n5: Save and Exit\n6: Exit\n");
    }

    return oper_idx;
}

//--------------------------------------------------------------------------------

tree_err_t 
GuessWord (TreeContext_t* TreeContext)
{
    DEBUG_ASSERT (TreeContext != NULL);

    TreeNode_t* CurNode = TreeContext->head;
    char Answer = 0;

    while (true) {
        printf ("Is it %s?\n", CurNode->node_data);

        Answer = GetAnswer ();

        if (CurNode->status == COND) {
            if (Answer) {
                CurNode = CurNode->cond_true;
            }
            else {
                CurNode = CurNode->cond_false;
            }
        }
        else {
            if (Answer) {
                printf ("gg ez\n");

                return TREE_SUCCESS;
            }
            else {
                printf ("I dont know what you you wished for.\nPlease, enter your word:");

                char NewWord[MAXSTRINGSIZE] = "";
                char Difference[MAXSTRINGSIZE] = "";

                ScanWord (NewWord);

                printf ("Please write the difference between %s and %s\n%s is ... ", NewWord, CurNode->node_data, NewWord);

                ScanWord (Difference);

                if (TreeInsert (TreeContext, NewWord, CurNode, Difference)) {
                    return TREE_ALLOC_ERR;
                }

                return TREE_SUCCESS;
            }
        }
    }
}

//--------------------------------------------------------------------------------

int 
GetAnswer (void)
{
    char Answer[MAXSTRINGSIZE] = "";

    if (toupper (*Answer) != 'Y' && toupper (*Answer) != 'N') {
        CleanBuffer ();

        printf ("Enter Y/n: ");

        scanf ("%s", Answer);
    }

    if (toupper (*Answer) == 'Y') {
        return 1;
    }
    else {
        return 0;
    }
}


//--------------------------------------------------------------------------------

tree_err_t 
DescribeWord (TreeContext_t* TreeContext)
{
    DEBUG_ASSERT (TreeContext != NULL);

    printf ("Enter the word which you want to describe: ");

    char word[COMMONSTRINGSIZE] = "";

    ScanWord (word);

    TreeNode_t* CurNode = TreeSearchNode (TreeContext, word);

    if (CurNode == NULL) {
        printf ("There is no %s in tree\n", word);
    }
    else {
        stack_t stack = {};
        stack_init (&stack, COMMONSTACKSIZE);

        GetWordDescription (TreeContext, CurNode, &stack);
        PrintWordDescription (CurNode, &stack, word);

        stack_destroy (&stack);
    }

    return TREE_SUCCESS;
}

//--------------------------------------------------------------------------------

TreeNode_t* 
TreeSearchNode (TreeContext_t* TreeContext, const char* word)
{
    DEBUG_ASSERT (TreeContext != NULL);

    char letter = 0;
    int  status = 0;
    stack_t stack = {};
    TreeNode_t* CurNode = TreeContext->head;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  //амир лох         

    stack_init (&stack, COMMONSTACKSIZE);

    for (int i = 0; i < TreeContext->size; i++) {
        if (strcmp (CurNode->node_data, word) == 0) {
            stack_destroy (&stack);
            return CurNode;
        }
        else if (status == 0) {
            TreeSearchIteration (&CurNode, &stack, &status, &letter);
        }
        else if (letter == 'L') {
            CurNode = CurNode->cond_false;

            if (strcmp (CurNode->node_data, word) == 0) {
            stack_destroy (&stack);
            return CurNode;
        }
            status = 0;
            TreeSearchIteration (&CurNode, &stack, &status, &letter);
        }
        else if (letter == 'R') {
            stack_data_t prev_data = {};
            stack_pop (&stack, &prev_data);
            CurNode = (TreeNode_t*) (prev_data.prev_node);
            status = 1;
            letter = prev_data.prev_edge;
        }
    }

    stack_destroy (&stack);

    return NULL;
}

//--------------------------------------------------------------------------------

tree_err_t 
TreeSearchIteration (TreeNode_t** CurNode, stack_t* stack, int* status, char* letter)
{
    if ((*CurNode)->cond_true) {
        stack_push (stack, {*CurNode, 'L'});

        *CurNode = (*CurNode)->cond_true;

        return TREE_SUCCESS;
    }
    else if ((*CurNode)->cond_false) {
        stack_push (stack, {*CurNode, 'R'});
        (*CurNode) = (*CurNode)->cond_false;
        return TREE_SUCCESS;
    }
    else {
        stack_data_t prev_data = {};
        stack_pop (stack, &prev_data);
        (*CurNode) = (TreeNode_t*) (prev_data.prev_node);
        *status = 1;
        *letter = prev_data.prev_edge;
    }

    return TREE_SUCCESS;
}

//--------------------------------------------------------------------------------

void 
CleanBuffer (void)
{
    char c = 0;

    while ((c = getchar ()) != '\n') {
        if (c == EOF) {
            return;
        }
    }
}

//--------------------------------------------------------------------------------

tree_err_t 
CompareWords (TreeContext_t* TreeContext)
{
    DEBUG_ASSERT (TreeContext != NULL);
    
    char word_1[MAXSTRINGSIZE] = "";
    char word_2[MAXSTRINGSIZE] = "";

    printf ("Enter the words which you want to compare: ");

    ScanWord (word_1);
    ScanWord (word_2);

    TreeNode_t* CurNode_1 = TreeSearchNode (TreeContext, word_1);
    TreeNode_t* CurNode_2 = TreeSearchNode (TreeContext, word_2);

    if (CheckForWords (CurNode_1, CurNode_2)) {
        return TREE_NO_WORD_IN_SPACE;
    }
    
    stack_t stack_1 = {};
    stack_t stack_2 = {};

    stack_init (&stack_1, COMMONSTACKSIZE);
    stack_init (&stack_2, COMMONSTACKSIZE);

    GetWordDescription (TreeContext, CurNode_1, &stack_1);
    GetWordDescription (TreeContext, CurNode_2, &stack_2);

    PrintWordsCompare (word_1, word_2, &stack_1, &stack_2, CurNode_1, CurNode_2);

    stack_destroy (&stack_1);
    stack_destroy (&stack_2);
    
    return TREE_SUCCESS;
}

//--------------------------------------------------------------------------------

tree_err_t 
GetWordDescription (TreeContext_t* TreeContext, TreeNode_t* CurNode, stack_t* stack)
{
    DEBUG_ASSERT (TreeContext != NULL);

    char letter = 0;
    TreeNode_t* OldNode = CurNode;

    CurNode = CurNode->prev_node;

    if (CurNode->cond_true == OldNode) {
        letter = 'Y';
    }
    else {
        letter = 'N';
    }

    while (CurNode != NULL) {
        stack_push (stack, {CurNode, letter});

        OldNode = CurNode;

        CurNode = CurNode->prev_node;

        if ((CurNode != NULL) && CurNode->cond_true == OldNode) {
            letter = 'Y';
        }
        else {
            letter = 'N';
        }
    }

    return TREE_SUCCESS;
}

//--------------------------------------------------------------------------------

void 
PrintWordDescription (TreeNode_t* CurNode, stack_t* stack, const char* word)
{
    stack_data_t prev_data = {};

    stack_pop (stack, &prev_data);

    CurNode = (TreeNode_t*) (prev_data.prev_node);

    printf ("%s is", word);

    PrintWordParameters (CurNode, stack, prev_data);

    printf ("\n");
}

//--------------------------------------------------------------------------------

tree_err_t 
CheckForWords (TreeNode_t* CurNode_1, TreeNode_t* CurNode_2)
{
    if (CurNode_1 == NULL) {
        printf ("There is no first word\n");
        if (CurNode_2 == NULL) {
            printf ("There is no second word\n");
        }

        return TREE_NO_WORD_IN_SPACE;
    }
    else if (CurNode_2 == NULL) {
        printf ("There is no second word\n");

        return TREE_NO_WORD_IN_SPACE;
    }

    return TREE_SUCCESS;
}

//--------------------------------------------------------------------------------

tree_err_t 
PrintWordsCompare (const char* word_1, const char* word_2, stack_t* stack_1, stack_t* stack_2, TreeNode_t* Node_1, TreeNode_t* Node_2)
{
    TreeNode_t* CurNode_1 = NULL;
    TreeNode_t* CurNode_2 = NULL;

    stack_data_t prev_data_1 = {};
    stack_data_t prev_data_2 = {};

    char letter_1 = 0;
    char letter_2 = 0;

    stack_pop (stack_1, &prev_data_1);
    stack_pop (stack_2, &prev_data_2);

    CurNode_1 = (TreeNode_t*) (prev_data_1.prev_node);
    CurNode_2 = (TreeNode_t*) (prev_data_2.prev_node);

    letter_1 = prev_data_1.prev_edge;
    letter_2 = prev_data_2.prev_edge;

    if (letter_1 == letter_2) {
        printf ("%s and %s", word_1, word_2);

        while (letter_1 == letter_2) {
            if (letter_1 == 'Y') {
                printf (" %s,", CurNode_1->node_data);
            }
            else {
                printf (" no %s,", CurNode_1->node_data);
            }

            if (stack_pop (stack_1, &prev_data_1) == STACK_NO_EL_TO_POP) {
                break;
            }
            if (stack_pop (stack_2, &prev_data_2) == STACK_NO_EL_TO_POP) {
                break;
            }
            CurNode_1 = (TreeNode_t*) (prev_data_1.prev_node);
            CurNode_2 = (TreeNode_t*) (prev_data_2.prev_node);

            letter_1 = prev_data_1.prev_edge;
            letter_2 = prev_data_2.prev_edge;
        }
        
        printf ("but %s", word_1);

        PrintWordParameters (CurNode_1, stack_1, prev_data_1);

        printf ("\nwhile %s", word_2);

        PrintWordParameters (CurNode_2, stack_2, prev_data_2);

        printf ("\n");
    }
    else {
        stack_push (stack_1, prev_data_1);
        stack_push (stack_2, prev_data_2);

        PrintWordDescription (Node_1, stack_1, word_1);
        printf ("While ");
        PrintWordDescription (Node_2, stack_2, word_2);
    }

    return TREE_SUCCESS;
}

//--------------------------------------------------------------------------------

void 
PrintWordParameters (TreeNode_t* CurNode, stack_t* stack, stack_data_t prev_data)
{
    char letter = prev_data.prev_edge;

    while (CurNode != NULL) {
            if (letter == 'Y') {
                printf (" %s,", CurNode->node_data);
            }
            else {
                printf (" no %s,", CurNode->node_data);
            }

            if (stack_pop (stack, &prev_data) == STACK_NO_EL_TO_POP) {
                break;
            }

            CurNode = (TreeNode_t*) (prev_data.prev_node);
            letter = prev_data.prev_edge;
        }
}

//--------------------------------------------------------------------------------

void 
ScanWord (char* word)
{
    CleanBuffer ();

    scanf ("%[^\n]", word);
}

//--------------------------------------------------------------------------------