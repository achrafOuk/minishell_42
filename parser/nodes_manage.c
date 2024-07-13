/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nodes_manage.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 16:57:04 by aerrfig           #+#    #+#             */
/*   Updated: 2024/07/13 09:16:41 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_cmd	*get_last_node_cmd(t_cmd **head)
{
	t_cmd	*node;

	node = *head;
	if (!head)
		return (NULL);
	if (!*head)
		return (*head);
	while (node->next)
		node = node->next;
	return (node);
}

void	lst_add_back_cmd(t_cmd **head, t_cmd *new_node)
{
	t_cmd	*node;

	if (!new_node || !head)
		return ;
	if (!*head)
	{
		new_node->index = 0;
		*head = new_node;
		return ;
	}
	node = get_last_node_cmd(head);
	new_node->index = node->index + 1;
	node->next = new_node;
	node->next->prev = node;
}

t_redirection	*get_last_node_red(t_redirection **head)
{
	t_redirection	*node;

	node = *head;
	if (!head)
		return (NULL);
	if (!*head)
		return (*head);
	while (node->next)
		node = node->next;
	return (node);
}

void	lst_add_back_red(t_redirection **head, t_redirection *new_node)
{
	t_redirection	*node;

	if (!new_node || !head)
		return ;
	if (!*head)
	{
		*head = new_node;
		return ;
	}
	node = get_last_node_red(head);
	node->next = new_node;
}

t_redirection	*create_rid(t_token *token, t_gc **gc)
{
	t_redirection	*red;

	if (!token)
		return (0);
	red = su_malloc(sizeof(struct s_redirection), gc);
	if (!red)
		return (0);
	red->file_name = ft_strdup(token->next->str, gc);
	red->token = token->type;
	red->next = NULL;
	return (red);
}
