/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_tree.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/12 18:11:59 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/15 18:14:53 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tree.h"

void    find_logical_operators_im(t_tree **tree, t_token  *token, int inside_paratesis)
{
    int count_parantesis;

    count_parantesis = 0;
    while (token)
    {
        if (token->type == OPEN_BRAC)
        {
            count_parantesis++;
        }
        else if (token->type == CLOSED_BRAC)
        {
            count_parantesis--;
            if (inside_paratesis && !count_parantesis)
            {
                return ;
            }
        }
        else if (!token->is_visited && (token->type == AND || token->type == OR))
        {
            if ((!count_parantesis && !inside_paratesis) || (count_parantesis == 1 && inside_paratesis))
            {
                token->is_visited = 1;
                *tree = insert(*tree, token);
                if (!*tree)
                    return ;
            }
        }
        token = token->next;
    }
}

void    find_pipe_im(t_tree **tree, t_token  *token, int inside_paratesis)
{
    int count_parantesis;

    count_parantesis = 0;
    while (token)
    {
        if (token->type == OPEN_BRAC)
        {
            count_parantesis++;
        }
        else if (token->type == CLOSED_BRAC)
        {
            count_parantesis--;
            if (inside_paratesis && !count_parantesis)
            {
                return ;
            }
        }
        else if (!token->is_visited && (token->type == PIPE))
        {
            if ((!count_parantesis && !inside_paratesis) || (count_parantesis == 1 && inside_paratesis))
            {
                token->is_visited = 1;
                *tree = insert(*tree, token);
                if (!*tree)
                    return ;
            }
        }
        token = token->next;
    }

}

t_token *find_unvisited_parantesis(t_token   *tokens)
{
    while (tokens)
    {
        if (tokens->type == OPEN_BRAC && !tokens->is_visited)
            return (tokens);
        tokens = tokens->next;
    }
    return (NULL);
}

void    fill_tree_with_words(t_tree **tree, t_token    *tokens)
{
    while (tokens)
    {
        if (tokens->type == WORD)
        {
            *tree = insert(*tree, tokens);
        }
        tokens = tokens->next;
    }
}

void    build_expression_tree(t_tree **tree, t_token   *tokens, int inside_paratesis)
{
    t_token  *token;

    find_logical_operators_im(tree, tokens, inside_paratesis);
    find_pipe_im(tree, tokens, inside_paratesis);
    token = find_unvisited_parantesis(tokens);
    if (tokens->type == OPEN_BRAC)
        tokens->is_visited = 1;
    while (token)
    {
        build_expression_tree(tree, token, 1);
        token = find_unvisited_parantesis(tokens);
    }
}

void    fill_tree(t_tree **tree, t_token   *tokens)
{
    if (!tokens)
        return ;
    build_expression_tree(tree, tokens, 0);
    fill_tree_with_words(tree, tokens);
}