/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/04 14:42:19 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/23 15:40:11 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenizer.h"
#include "../clean_memory/clean_memory.h"

t_token	*get_tokens(char *prompt, t_gc **gc)
{
	char	**lex;
	char	**s;
	t_token	*tokens;

	lex = js_split(prompt, " 	()><|&", gc);
	if (!lex)
		return (NULL);
	s = join_specials(lex, gc);
	if (!s)
		return (NULL);
	tokens = tokenize(s, gc);
	return (tokens);
}
