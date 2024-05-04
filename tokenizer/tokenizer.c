/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/04 14:42:19 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/04 15:23:08 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenizer.h"

t_token *get_tokens(char *prompt) 
{
    char **lex;
    char **s;
    t_token *tokens;

    lex = js_split(prompt, " 	'\"()><|&");
    if (!lex)
        return (NULL);
	s = join_specials(lex);
    if (!s)
        return (NULL);
	tokens = tokenize(s);
    return (tokens);
}