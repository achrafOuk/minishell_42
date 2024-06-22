
#include "../minishell.h"

t_tree	*build_tree(t_tree *tree, t_cmd **tokens, t_gc **gc);

t_tree	*build_cmd(t_tree *tree, t_cmd *tokens, t_gc **gc)
{
	return (tree);
}

t_tree	*build_pipes_subtree(t_tree *tree, t_cmd **tokens, t_gc **gc)
{
	t_tree	*left_n;
	t_tree	*right_n;
	t_tree	*head;

	if (!*tokens)
		return (NULL);
	else
		printf("%d\n", (*tokens)->type);
	left_n = create_node(*tokens, gc);
	*tokens = (*tokens)->next;
	head = NULL;
	while (*tokens && (*tokens)->type == PIPE)
	{
		head = create_node(*tokens, gc);
		*tokens = (*tokens)->next;
		head->left = left_n;
		head->right = build_pipes_subtree(head->right, tokens, gc);
	}
	if (head == NULL)
		return (left_n);
	return (head);
}

t_tree	*build_tree(t_tree *tree, t_cmd **tokens, t_gc **gc)
{
	t_tree	*left;
	t_tree	*op;

	left = build_pipes_subtree(tree, tokens, gc);
	return (left);
}

t_tree	*fill_tree(t_tree *tree, t_cmd *tokens, t_gc **gc)
{
	if (!tokens)
		return (NULL);
	return (build_pipes_subtree(tree, &tokens, gc));
}
