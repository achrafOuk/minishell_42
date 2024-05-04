/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_tree.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/04 15:35:07 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/04 17:16:56 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tree.h"


t_tree  *create_tree_tokens(t_token *tokens)
{
    t_token *head;
    t_tree *tree;

    tree = NULL;
    if (!tokens)
    {
        return (tree);
    }
    head = tokens;
    while (head)
    {
        if (!ft_strcmp(head->str, "||") || !ft_strcmp(head->str, "&&"))
        {
            tree = insert(tree, *head);
            if (head->next)
                tree = insert(tree, *(head->next));
        }
        head = head->next;
    }
    head = tokens;
    while (head)
    {
        if (!ft_strcmp(head->str, "|"))
        {
            tree = insert(tree, *head);
            if (head->next)
                tree = insert(tree, *(head->next));
        }
        head = head->next;
    }
    tree = insert(tree, *tokens);
    return (tree);
}

t_tree  *build_tree(t_token *tokens)
{
    t_tree  *tree_token;

    if (!tokens)
        return (NULL);
    tree_token = create_tree_tokens(tokens);
    return (tree_token);
}