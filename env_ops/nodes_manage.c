/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nodes_manage.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/03 18:42:03 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/05 15:18:45 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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

t_env	*create_env(char *str, t_gc **gc)
{
	t_env	*node;

	node = su_malloc(sizeof(struct s_env), gc);
	if (!node || !str)
		return (0);
	node->en = ft_strdup(str, gc);
	node->next = NULL;
	return (node);
}

t_env	*create_env_pair(t_val_var pair, t_gc **gc)
{
	t_env	*node;

	node = su_malloc(sizeof(struct s_env), gc);
	if (!node)
		return (0);
	node->en = ft_strjoin(pair.var, "=", gc);
	node->en = ft_strjoin(node->en, pair.val, gc);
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
