/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_tokens.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 18:01:10 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/18 18:01:12 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "clean_memory.h"

void	free_tokens(t_token *tokens)
{
	t_token	*tmp;

	while (tokens)
	{
		tmp = tokens;
		tokens = tokens->next;
		free_str(tmp->str);
		free(tmp);
	}
}
