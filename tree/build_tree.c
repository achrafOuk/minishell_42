/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_tree.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/04 15:35:07 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/06 11:46:45 by aerrfig          ###   ########.fr       */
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
        if (head->type == OR || head->type == AND)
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
        if (head->type == PIPE)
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
