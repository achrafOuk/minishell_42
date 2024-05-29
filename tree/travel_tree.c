/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   travel_tree.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 14:22:16 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/29 17:12:22 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "tree.h"

void	travel_tree(t_tree	*tree, t_env **env, t_gc **gc, int	status)
{
	if (tree == NULL)
		return ;
	if (status != 0)
		return ;
	travel_tree(tree->left,env, gc, status);
	if (tree->token->type == 0)
	{
		tree->token = get_cmd(tree->token, env, gc);
		printf("cmd:%s\n", tree->token->str[0]);
	}
	travel_tree(tree->right,env, gc, status);
}
		 
