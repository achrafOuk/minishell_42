/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/02 13:18:47 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/05 15:19:39 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	identify(char *str)
{
	if (!ft_strncmp(str, ">>"))
		return (APPEND);
	else if (!ft_strncmp(str, "<<"))
		return (HERE_DOC);
	else if (!ft_strncmp(str, "||"))
		return (OR);
	else if (!ft_strncmp(str, "&&"))
		return (AND);
	else if (!ft_strncmp(str, "<"))
		return (IN_RID);
	else if (!ft_strncmp(str, ">"))
		return (OUT_RID);
	else if (!ft_strncmp(str, "|"))
		return (PIPE);
	else if (!ft_strncmp(str, "("))
		return (OPEN_BRAC);
	else if (!ft_strncmp(str, ")"))
		return (CLOSED_BRAC);
	return (WORD);
}

t_token	*create_token(char *str, int i, t_gc **gc)
{
	t_token	*token;

	token = su_malloc(sizeof(struct s_token), gc);
	if (!token)
		return (0);
	token->index = i;
	token->is_visited = 0;
	token->str = ft_strdup(str, gc);
	token->type = identify(str);
	token->next = NULL;
	token->prev = NULL;
	return (token);
}

t_token	*tokenize(char **str, t_gc **gc)
{
	int		i;
	t_token	*res;

	i = 0;
	res = NULL;
	while (str[i])
	{
		lst_add_back(&res, create_token(str[i], i, gc));
		i++;
	}
	return (res);
}
