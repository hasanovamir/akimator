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

//————————————————————————————————————————————————————————————————————————————————

typedef enum
{
    TREE_SUCCESS,
    TREE_OPEN_FILE_ERR,
    TREE_SYS_FUNC_ERR,
    TREE_ALLOC_ERR,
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
void        TreeDestroy         (TreeContext_t* TreeContext);
tree_err_t  TreeInit            (TreeContext_t* TreeContext);
tree_err_t  TreeInit            (TreeContext_t* TreeContext);
tree_err_t  UserInteraction     (TreeContext_t* TreeContext);
tree_err_t  GuessWord           (TreeContext_t* TreeContext);
tree_err_t  DescribeWord        (TreeContext_t* TreeContext);
TreeNode_t* MyAlloc             (TreeContext_t* TreeContext, int count);
TreeNode_t* TreeSearchNode      (TreeContext_t* TreeContext, const char* word);
tree_err_t  TreeSearchIteration (TreeNode_t* CurNode, stack_t* stack, int* status, char* letter);
tree_err_t  TreeInsert          (TreeContext_t* TreeContext, tree_data_t val, TreeNode_t* ParentNode, tree_data_t cond);

//————————————————————————————————————————————————————————————————————————————————

#ifndef N_DEBUG
#define DEBUG_ASSERT(cond)\
if (!cond)\
{\
    fprintf(stderr, COLOR_RED "%s" COLOR_RESET " in %s:%d func:%s\n", #cond, __FILE__, __LINE__, __PRETTY_FUNCTION__);\
    exit(1);\
}
#else
#define DEBUG_ASSERT(cond) ;
#endif //N_DEBUG

//————————————————————————————————————————————————————————————————————————————————

#define PRINTERR(str)\
fprintf (stderr, COLOR_RED "%s" COLOR_RESET " in %s:%d in %s", #str, __FILE__, __LINE__, __PRETTY_FUNCTION__);

//————————————————————————————————————————————————————————————————————————————————

#endif // TREE_H