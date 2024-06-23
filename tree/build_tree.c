
#include "../minishell.h"

t_tree	*build_tree(t_cmd **tokens, t_gc **gc);


t_tree	*build_command(t_cmd **tokens, t_gc **gc)
{
	t_tree	*left_n;

	if ((*tokens)->type == OPEN_BRAC)
	{
		*tokens = (*tokens)->next;
		left_n = build_tree(tokens, gc);
		if (*tokens && (*tokens)->type == CLOSED_BRAC)
			*tokens = (*tokens)->next;
		return (left_n);
	}
	left_n = create_node(*tokens, gc);
	*tokens = (*tokens)->next;
	return (left_n);
}

t_tree	*build_pipes_subtree(t_cmd **tokens, t_gc **gc)
{
	t_tree	*left_n;
	t_tree	*right_n;
	t_tree	*head;

	if (!*tokens)
		return (NULL);
	left_n = build_command(tokens, gc);
	head = NULL;
	while (*tokens && (*tokens)->type == PIPE)
	{
		head = create_node(*tokens, gc);
		*tokens = (*tokens)->next;
		head->left = left_n;
		head->right = build_pipes_subtree(tokens, gc);
	}
	if (!head)
		return (left_n);
	return (head);
}

t_tree	*build_tree(t_cmd **tokens, t_gc **gc)
{
	t_tree	*left;
	t_tree	*subtree;

	left = build_pipes_subtree(tokens, gc);
	while (*tokens && ((*tokens)->type == AND || (*tokens)->type == OR))
	{
		subtree = create_node(*tokens, gc);
		*tokens = (*tokens)->next;
		subtree->right = build_pipes_subtree(tokens, gc);
		subtree->left = left;
		left = subtree;
	}
	return (left);
}

t_tree	*fill_tree(t_tree *tree, t_cmd *tokens, t_gc **gc)
{
	if (!tokens)
		return (NULL);
	return (build_tree(&tokens, gc));
}
