/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wild_cards_exp2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/01 14:11:29 by aerrfig           #+#    #+#             */
/*   Updated: 2024/07/11 08:26:33 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_expression	*create_expr(char *str, int wild, t_gc **gc)
{
	t_expression	*node;

	node = su_malloc(sizeof(struct s_expression), gc);
	if (!node || !str)
		return (0);
	node->exp = str;
	node->is_wild_card = wild;
	node->next = NULL;
	return (node);
}

void	lst_add_back_expr(t_expression **head, t_expression *new_node)
{
	t_expression	*node;

	node = *head;
	if (!new_node || !head)
		return ;
	if (!*head)
	{
		*head = new_node;
		return ;
	}
	while (node->next)
		node = node->next;
	node->next = new_node;
}

int	count_wild_exp(t_expression **exps)
{
	t_expression	*expressions;
	int				count;

	count = 0;
	if (!exps || !*exps)
		return (0);
	expressions = *exps;
	while (expressions)
	{
		if (!expressions->is_wild_card)
			count++;
		else
			count += expand_wild_cards_counter(expressions->exp, ".");
		expressions = expressions->next;
	}
	return (count);
}

char	**wild_cards_expand(t_expression **exps, t_gc **gc)
{
	t_expression	*expressions;
	char			**args;
	char			**tmp;
	t_exanding		ex;

	ex.j = 0;
	if (!exps | !*exps)
		return (0);
	args = su_malloc(((count_wild_exp(exps) + 1) * sizeof(char *)), gc);
	expressions = *exps;
	while (expressions)
	{
		if (!expressions->is_wild_card)
			args[ex.j++] = ft_strdup(expressions->exp, gc);
		else
		{
			tmp = expand_wild_card(expressions->exp, ".", gc);
			ex.i = -1;
			while (tmp && tmp[++ex.i])
				args[ex.j++] = ft_strdup(tmp[ex.i], gc);
		}
		expressions = expressions->next;
	}
	args[ex.j] = 0;
	return (args);
}
