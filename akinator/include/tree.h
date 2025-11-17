#ifndef TREE_H
#define TREE_H

//————————————————————————————————————————————————————————————————————————————————

#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "colors.h"
#include "stack.h"

//————————————————————————————————————————————————————————————————————————————————

typedef char* tree_data_t;

//————————————————————————————————————————————————————————————————————————————————

const int ALLOCSTARTCAPACITY = 1024;
const int MAXSTRINGSIZE      = 256;
const int MAXCOMMANDSIZE     = 128;
const int MAXFILENAMESIZE    = 32;
const int COMMONSTACKSIZE    = 128;
const int CommonStringSize   = 100;

//————————————————————————————————————————————————————————————————————————————————

typedef enum
{
    TREE_SUCCESS,
    TREE_OPEN_FILE_ERR,
    TREE_SYS_FUNC_ERR,
    TREE_ALLOC_ERR,
    TREE_INVALID_FILE_SIZE,
    TREE_NO_WORD_IN_SPACE,
} tree_err_t;

//————————————————————————————————————————————————————————————————————————————————

typedef enum
{
    COND = 0,
    WORD = 1,
} tree_data_val_t;

//————————————————————————————————————————————————————————————————————————————————

struct TreeNode_t {
    int         idx;
    tree_data_t data;
    TreeNode_t* prev_node;
    TreeNode_t* cond_true;
    TreeNode_t* cond_false;
    tree_data_val_t status;
};

//————————————————————————————————————————————————————————————————————————————————

struct TreeContext_t {
    int size;
    int src_cap;
    int src_size;
    int num_calls;
    char* string_src;
    TreeNode_t* head;
    TreeNode_t* node_src;
};

//————————————————————————————————————————————————————————————————————————————————

int         GetAnswer           (void);
int         GetOperationIdx     (void);
void        CleanBuffer         (void);
void        PrintNode           (const TreeNode_t* Node, char* NodeBuffer);
void        PrintWordDescription (TreeNode_t* CurNode, stack_t* stack, const char* word);
void        TreeDestroy         (TreeContext_t* TreeContext);
tree_err_t  TreeInit            (TreeContext_t* TreeContext);
tree_err_t  TreeInit            (TreeContext_t* TreeContext);
tree_err_t  UserInteraction     (TreeContext_t* TreeContext);
tree_err_t  GuessWord           (TreeContext_t* TreeContext);
tree_err_t  DescribeWord        (TreeContext_t* TreeContext);
tree_err_t  WriteTreeToFile     (TreeContext_t* TreeContext);
tree_err_t  CompareWords        (TreeContext_t* TreeContext);
TreeNode_t* MyAlloc             (TreeContext_t* TreeContext, int count);
TreeNode_t* TreeSearchNode      (TreeContext_t* TreeContext, const char* word);
tree_err_t  MakeNode            (TreeContext_t* TreeContext, TreeNode_t** Node);
tree_err_t  ReadBuffer          (char* buffer, const char* FileName, int size);
tree_err_t  TreeReadDataBase    (TreeContext_t* TreeContext, const char* FileName);
TreeNode_t* ReadNode            (TreeContext_t* TreeContext, TreeNode_t* ParentNode, char* buffer, int* pos);
tree_err_t  AkinatorStart       ( TreeContext_t* TreeContext );
tree_err_t  TreeSearchIteration (TreeNode_t** CurNode, stack_t* stack, int* status, char* letter);
tree_err_t  TreeInsert          (TreeContext_t* TreeContext, tree_data_t val, TreeNode_t* ParentNode, tree_data_t cond);
tree_err_t 
PrintWordsCompare (const char* word_1, const char* word_2, stack_t* stack_1, stack_t* stack_2, TreeNode_t* Node_1, TreeNode_t* Node_2);
tree_err_t 
CheckForWords (TreeNode_t* CurNode_1, TreeNode_t* CurNode_2);
void 
PrintWordDescription (TreeNode_t* CurNode, stack_t* stack, const char* word);
tree_err_t 
GetWordDescription (TreeContext_t* TreeContext, TreeNode_t* Node, stack_t* stack);
tree_err_t 
CompareWords (TreeContext_t* TreeContext);

//————————————————————————————————————————————————————————————————————————————————

#define PRINTERR(str)\
fprintf (stderr, COLOR_RED "%s" COLOR_RESET " in %s:%d in %s", #str, __FILE__, __LINE__, __PRETTY_FUNCTION__);

//————————————————————————————————————————————————————————————————————————————————

#endif // TREE_H