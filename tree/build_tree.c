
#include "../minishell.h"

t_tree	*build_tree(t_tree *tree, t_cmd **tokens, t_gc **gc);


t_tree	*build_pipes_subtree(t_tree *tree, t_cmd **tokens, t_gc **gc)
{
	t_tree	*left_n;
	t_tree	*right_n;
	t_tree	*head;

	if (!*tokens)
		return (NULL);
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
	if (!head)
		return (left_n);
	return (head);
}

t_tree	*build_tree(t_tree *tree, t_cmd **tokens, t_gc **gc)
{
	t_tree	*left;
	t_tree	*subtree;
	t_tree	*op;

	left = build_pipes_subtree(tree, tokens, gc);
	op = NULL;
	while (*tokens && ((*tokens)->type == AND || (*tokens)->type == OR))
	{
		subtree = create_node(*tokens, gc);
		*tokens = (*tokens)->next;
		subtree->right = build_pipes_subtree(subtree->right, tokens, gc);
		subtree->left = left;
		left = subtree;
	}
	if (!tree)
		return (left);
	return (tree);
}

t_tree	*fill_tree(t_tree *tree, t_cmd *tokens, t_gc **gc)
{
	if (!tokens)
		return (NULL);
	return (build_tree(tree, &tokens, gc));
}
