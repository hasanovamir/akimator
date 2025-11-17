#include "tree.h"

//--------------------------------------------------------------------------------

tree_err_t 
TreeInit (TreeContext_t* TreeContext)
{
    DEBUG_ASSERT (TreeContext != NULL);

    TreeContext->node_src   = (TreeNode_t*) calloc (ALLOCSTARTCAPACITY, sizeof (TreeNode_t));

    TreeContext->string_src = (char*) calloc (ALLOCSTARTCAPACITY * CommonStringSize, sizeof (char));

    if (TreeContext->node_src == NULL || TreeContext->string_src == NULL)
    {
        PRINTERR (TREE_ALLOC_ERR);
        return   (TREE_ALLOC_ERR);
    }

    TreeContext->src_cap = ALLOCSTARTCAPACITY;

    TreeContext->head = MyAlloc (TreeContext, 1);

    if (TreeContext->head == NULL) {
        return TREE_ALLOC_ERR;
    }

    strcpy (TreeContext->head->data, "nothing");
    TreeContext->head->idx    = 0;
    TreeContext->head->status = WORD;

    return TREE_SUCCESS;
}

//--------------------------------------------------------------------------------

TreeNode_t*
MyAlloc (TreeContext_t* TreeContext, int count)
{
    DEBUG_ASSERT (TreeContext != NULL);

    if (TreeContext->src_size + count >= TreeContext->src_cap)
    {
        TreeNode_t* node_tmp = (TreeNode_t*) realloc (TreeContext->node_src, TreeContext->src_cap * 2);
        char*       str_tmp  = (char*) realloc (TreeContext->string_src, TreeContext->src_cap * 2 * CommonStringSize);

        if (node_tmp == NULL || str_tmp == NULL) {
            PRINTERR (TREE_ALLOC_ERR);
            return NULL;
        }

        TreeContext->string_src = str_tmp;
        TreeContext->node_src   = node_tmp;
        TreeContext->src_cap *= 2;
    }

    TreeNode_t* NewNode = TreeContext->node_src + TreeContext->src_size;

    NewNode->data = TreeContext->string_src + CommonStringSize * TreeContext->src_size;
    NewNode->idx  = TreeContext->src_size; 

    TreeContext->src_size += count;

    return NewNode;
}

//--------------------------------------------------------------------------------

void 
TreeDestroy (TreeContext_t* TreeContext)
{
    DEBUG_ASSERT (TreeContext             != nullptr);
    DEBUG_ASSERT (TreeContext->node_src   != NULL);
    DEBUG_ASSERT (TreeContext->string_src != NULL);

    free (TreeContext->node_src  );
    free (TreeContext->string_src);

    TreeContext->node_src   = NULL;
    TreeContext->string_src = NULL;
}

//--------------------------------------------------------------------------------

tree_err_t 
AkinatorStart ( TreeContext_t* TreeContext )
{
    if ( TreeInit ( TreeContext ) ) {
        return TREE_ALLOC_ERR;
    }

    if ( TreeReadDataBase ( TreeContext, "tree_data_base.txt" ) ) {
        return TREE_ALLOC_ERR;
    }

    return TREE_SUCCESS;
}

//--------------------------------------------------------------------------------