#include "tree.h"
#include "common_dump.h"

//--------------------------------------------------------------------------------

tree_err_t UserInteraction (TreeContext_t* TreeContext) //подумать что она принимает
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
            TreeDump (TreeContext);
        }
        else if (oper_idx == 4) {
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

int GetOperationIdx (void)
{
    printf ("Enter index of one of the following commands:\n1: Guessing your word\n2: Description of the word\n3: Tree output\n4: Exit\n");

    int oper_idx = 0;

    while (true) {
        if (scanf ("%d", &oper_idx) == 1) {
            break;
        }

        while (getchar () != '\n') ;

        printf ("Enter index of one of the following commands\n:\t1: Guess your word\n\t2: Description of the word\n\t3: Tree output\n\t4: Exit\n");
    }

    return oper_idx;
}

//--------------------------------------------------------------------------------

tree_err_t GuessWord (TreeContext_t* TreeContext)
{
    DEBUG_ASSERT (TreeContext != NULL);

    TreeNode_t* CurNode = TreeContext->head;
    int Answer = 0;

    while (true) {
        printf ("Is it %s?\n", CurNode->data);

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

                char NewWord[100] = "", Difference[100] = "";

                scanf ("%s", NewWord);

                printf ("Please write the difference between %s and %s\n%s is ... ", NewWord, CurNode->data, NewWord);

                scanf ("%s", Difference);

                if (TreeInsert (TreeContext, NewWord, CurNode, Difference)) {
                    return TREE_ALLOC_ERR;
                }

                return TREE_SUCCESS;
            }
        }
    }
}

//--------------------------------------------------------------------------------

int GetAnswer (void)
{
    char Answer[100] = "";

    if (toupper (*Answer) != 'Y' && toupper (*Answer) != 'N') {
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

tree_err_t DescribeWord (TreeContext_t* TreeContext)
{
    DEBUG_ASSERT (TreeContext != NULL);

    char word[100] = "";

    printf ("Enter the word which you want to describe: ");

    scanf ("%s", word);

    TreeNode_t* CurNode = TreeSearchNode (TreeContext, word);

    if (CurNode == NULL) {
        printf ("There is no this word\n");
    }
    else {
        stack_t stack = {};
        stack_init (&stack, 100);

        CurNode = CurNode->prev_node;

        while (CurNode != NULL) {
            stack_push (&stack, {CurNode, 'Z'});
            CurNode = CurNode->prev_node;
        }

        stack_data_t prev_data = {};
        stack_pop (&stack, &prev_data);
        CurNode = (TreeNode_t*) (prev_data.PrevNode);

        printf ("%s is", word);

        while (CurNode != NULL) {
            printf (" %s", CurNode->data);
            stack_data_t prev_data = {};
            stack_pop (&stack, &prev_data);
            CurNode = (TreeNode_t*) (prev_data.PrevNode);
        }

        stack_destroy (&stack);
        printf ("\n");
    }

    return TREE_SUCCESS;
}

//--------------------------------------------------------------------------------

TreeNode_t* TreeSearchNode (TreeContext_t* TreeContext, const char* word)
{
    DEBUG_ASSERT (TreeContext != NULL);

    char letter = 0;
    int  status = 0;
    stack_t stack = {};
    TreeNode_t* CurNode = TreeContext->head;

    stack_init (&stack, 100);

    while (CurNode != NULL) {
        if (status == 0) {
            TreeSearchIteration (CurNode, &stack, &status, &letter);
        }
        else if (letter == 'L') {
            CurNode = CurNode->cond_false;
            TreeSearchIteration (CurNode, &stack, &status, &letter);
        }
        else {
            stack_data_t prev_data = {};
            stack_pop (&stack, &prev_data);
            CurNode = (TreeNode_t*) (prev_data.PrevNode);
            status = 1;
            letter = prev_data.PrevEdge;
        }

        if (strcmp (CurNode->data, word) == 0) {
            stack_destroy (&stack);
            return CurNode;
        }
    }

    stack_destroy (&stack);

    return NULL;
}

//--------------------------------------------------------------------------------

tree_err_t TreeSearchIteration (TreeNode_t* CurNode, stack_t* stack, int* status, char* letter)
{
    if (CurNode->cond_true) {
        stack_push (stack, {CurNode, 'L'});
        CurNode = CurNode->cond_true;
        return TREE_SUCCESS;
    }
    else if (CurNode->cond_false) {
        stack_push (stack, {CurNode, 'R'});
        CurNode = CurNode->cond_false;
        return TREE_SUCCESS;
    }
    else {
        stack_data_t prev_data = {};
        stack_pop (stack, &prev_data);
        CurNode = (TreeNode_t*) (prev_data.PrevNode);
        *status = 1;
        *letter = prev_data.PrevEdge;
    }
}

//--------------------------------------------------------------------------------