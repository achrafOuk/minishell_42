/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nodes_manage.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/03 18:42:03 by aerrfig           #+#    #+#             */
/*   Updated: 2024/05/23 11:22:49 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "env_ops.h"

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
	if (!node || !str)
		return (0);
	node->en = ft_strdup(str);
	node->next = NULL;
	return (node);
}

t_env	*create_env_pair(t_val_var pair)
{
	t_env	*node;

	node = malloc(sizeof(struct s_env));
	if (!node)
		return (0);
	node->en = ft_strjoin(pair.var, "=", 1);
	node->en = ft_strjoin(node->en, pair.val, 3);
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

void	delete_env(t_env *env)
{
	if (env)
	{
		free(env->en);
		free(env);
	}
	env = NULL;
}
