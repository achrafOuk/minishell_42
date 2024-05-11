
#ifndef TREE_H
# define TREE_H

# include <stdlib.h>
# include "../tokenizer/tokenizer.h"
# include "../utils/minishell_utils.h"

typedef struct s_tree
{
	t_token			token;
	struct s_tree	*right;
	struct s_tree	*left;
}	t_tree;

void	print_tree(t_tree *tree);

t_tree	*create_node(t_token token);
t_tree	*build_tree(t_token *tokens);
t_tree	*insert(t_tree *tree, t_token token);

#endif
