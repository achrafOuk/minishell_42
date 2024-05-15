/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/30 19:37:15 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/14 18:31:04 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tree.h"

t_tree *create_node(t_token *token)
{
    t_tree *node;

    node = malloc(sizeof(t_tree));
    if (node)
    {
        node->token = token;
        node->right = NULL;
        node->left = NULL;
    }
    return (node);
}

t_tree *insert(t_tree *tree, t_token *token)
{
    if (tree == NULL)
    {
        return (create_node(token));
    }
    if (tree->token->index < token->index)
    {
        tree->right = insert(tree->right, token);
    }
    else
    {
        tree->left = insert(tree->left, token);
    }
    return (tree);
}
