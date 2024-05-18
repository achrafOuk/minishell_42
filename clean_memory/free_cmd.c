/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 17:36:45 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/18 18:09:06 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_redirection(t_redirection	**redirections)
{
	t_redirection	*tmp;

	while (*redirections)
	{
		tmp = *redirections;
		*redirections = (*redirections)->next;
		free_str(tmp->file_name);
	}
	*redirections = NULL;
}

void	free_cmd(t_cmd **cmd)
{
	t_cmd	*tmp;

	while (*cmd)
	{
		tmp = *cmd;
		*cmd = (*cmd)->next;
		free_2d(tmp->str);
		free_redirection(&tmp->redirections);
	}
	*cmd = NULL;
}
