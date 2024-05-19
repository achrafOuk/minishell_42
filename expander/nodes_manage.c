/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nodes_manage.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/03 18:42:03 by aerrfig           #+#    #+#             */
/*   Updated: 2024/05/19 13:22:45 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expander.h"

t_env	*get_last_node_env(t_env **head)
{
	t_env	*node;

	node = *head;
	if (!head)
		return (NULL);
	if (!*head)
		return (*head);
	while (node->next)
		node = node->next;
	return (node);
}

t_env	*create_env(char *str)
{
	t_env	*node;

	node = malloc(sizeof(struct s_env));
	if (!node)
		return (0);
	node->en = ft_strdup(str);
	node->next = NULL;
	return (node);
}

void	lst_add_back_env(t_env **head, t_env *new_node)
{
	t_env	*node;

	if (!new_node || !head)
		return ;
	if (!*head)
	{
		*head = new_node;
		return ;
	}
	node = get_last_node_env(head);
	node->next = new_node;
}
