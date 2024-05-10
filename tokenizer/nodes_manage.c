/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nodes_manage.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/03 18:42:03 by aerrfig           #+#    #+#             */
/*   Updated: 2024/05/09 16:51:54 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenizer.h"

t_token	*get_last_node(t_token **head)
{
	t_token	*node;

	node = *head;
	if (!head)
		return (NULL);
	if (!*head)
		return (*head);
	while (node->next)
		node = node->next;
	return (node);
}

void	lst_add_back(t_token **head, t_token *new_node)
{
	t_token	*node;

	if (!new_node || !head)
		return ;
	if (!*head)
	{
		*head = new_node;
		return ;
	}
	node = get_last_node(head);
	node->next = new_node;
	node->next->prev = node;
}

void	del_token(t_token *token)
{
	if (!token)
		return ;
	free(token->str);
	token->str = NULL;
	free(token);
	return ;
}
