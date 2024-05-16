
#ifndef TREE_H
# define TREE_H
# include <stdlib.h>
#include "../parser/parser.h"
#include "../utils/minishell_utils.h"

typedef struct s_tree
{
	t_cmd	*token;
	struct s_tree *right;
	struct s_tree *left;
}	t_tree;

void    print_tree(t_tree *tree);

t_tree	*create_node(t_cmd *token);
t_tree	*insert(t_tree *tree, t_cmd *token);
void    fill_tree(t_tree **tree, t_cmd *tokens);

#endif
