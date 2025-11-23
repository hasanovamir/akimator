#ifndef AKINATOR_H
#define AKINATOR_H

//————————————————————————————————————————————————————————————————————————————————

#include "tree.h"

//————————————————————————————————————————————————————————————————————————————————

void       ScanWord             (char* word);
void       PrintWordDescription (TreeNode_t* CurNode, stack_t* stack, const char* word);
void       PrintWordParameters  (TreeNode_t* CurNode, stack_t* stack, stack_data_t prev_data);
tree_err_t UserInteraction      (TreeContext_t* TreeContext);
tree_err_t GuessWord            (TreeContext_t* TreeContext);
tree_err_t DescribeWord         (TreeContext_t* TreeContext);
tree_err_t CompareWords         (TreeContext_t* TreeContext);
tree_err_t AkinatorStart        (TreeContext_t* TreeContext);
tree_err_t CompareWords         (TreeContext_t* TreeContext);
tree_err_t CheckForWords        (TreeNode_t*    CurNode_1,   TreeNode_t* CurNode_2);
tree_err_t GetWordDescription   (TreeContext_t* TreeContext, TreeNode_t* Node, stack_t* stack);
tree_err_t PrintWordsCompare    (const char* word_1, const char* word_2, stack_t* stack_1, stack_t* stack_2, TreeNode_t* Node_1, TreeNode_t* Node_2);

//————————————————————————————————————————————————————————————————————————————————

#endif //AKINATOR_H