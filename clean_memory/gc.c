/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 16:56:20 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/05 16:56:22 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static t_gc	*get_last_node_gc(t_gc **head)
{
	t_gc	*node;

	node = *head;
	if (!head)
		return (0);
	if (!*head)
		return (*head);
	while (node->next)
		node = node->next;
	return (node);
}

static void	lst_add_back_gc(t_gc **head, t_gc *new_node)
{
	t_gc	*node;

	if (!new_node || !head)
		return ;
	if (!*head)
	{
		*head = new_node;
		return ;
	}
	node = get_last_node_gc(head);
	node->next = new_node;
}

void	*su_malloc(int size, t_gc **gc)
{
	void	*ptr;
	t_gc	*g;

	if (!gc)
	{
		ptr = malloc(size);
		if (!ptr)
			return (0);
		return (ptr);
	}
	ptr = malloc(size);
	if (!ptr)
		return (clean_all_memory(gc), (void *) NULL);
	g = malloc(sizeof(struct s_gc));
	if (!g)
		return (clean_all_memory(gc), (void *) NULL);
	g->ptr = ptr;
	g->next = 0;
	lst_add_back_gc(gc, g);
	return (ptr);
}

void	clean_all_memory(t_gc **garb)
{
	t_gc	*temp;
	t_gc	*gc;

	if (!garb || !*garb)
		return ;
	gc = *garb;
	while (gc)
	{
		temp = gc->next;
		free(gc->ptr);
		gc->ptr = NULL;
		free(gc);
		gc = temp;
	}
	(*garb) = NULL;
}
