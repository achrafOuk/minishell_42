/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   travel_tree.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 14:22:16 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/01 19:52:45 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../minishell.h"

void	find_cmd(t_tree	*tree, t_env **env, t_gc **gc)
{
	if (!tree)
		return ;
	find_cmd(tree->left, env, gc);
	tree->token = get_cmd(tree->token, env, gc);
	find_cmd(tree->right, env, gc);
}

void	first_child_im(t_cmd *cmd, int pipes[2], t_tree *old_pipe)
{
	if (old_pipe != NULL)
	{
		close(old_pipe->pipe[0]);
		if (dup2(old_pipe->pipe[1], 1) == -1)
			(ft_error("error duping"), exit(1));
		close(old_pipe->pipe[1]);
	}
	close(pipes[0]);
	if (dup2(pipes[1], 1) == -1)
		(ft_error("error duping"), exit(1));
	close(pipes[1]);
	if (execve(cmd->str[0],cmd->str ,NULL)  == -1)
	{
		ft_error("shell: error runnning the command");
		exit (127);
	}
}

void	second_child_im(t_cmd *cmd, int pipe[2], t_tree *old_pipe)
{
	/*if (old_pipe != NULL)
	{
		dprintf(2,"n\n");
		close(old_pipe->pipe[0]);
		if (dup2(old_pipe->pipe[1], 1) == -1)
			(ft_error("error duping"), exit(1));
		close(old_pipe->pipe[1]);
	}*/
	close(pipe[1]);
	if (dup2(pipe[0], 0) == -1)
		(ft_error("error duping"), exit(1));
	close(pipe[0]);
	if (execve(cmd->str[0],cmd->str ,NULL)  == -1)
	{
		ft_error("shell: error runnning the command");
		exit (127);
	}
}

void	execute_pipes(t_tree *left, t_tree *right, t_tree *old_head, t_tree *tree)
{
	int pid;
	int pid1;

	 if (pipe(tree->pipe) == -1) 
		 (ft_error("resource are unvalivable"), exit(1));
	pid = fork();
	if (pid == -1)
		(ft_error("cannot create child"), exit(1));
	if (pid == 0)
	{
		first_child_im(left->token, tree->pipe, old_head);
	}
	else
	{
		pid1 = fork();
		if (pid1 == -1)
			(ft_error("cannot create child"), exit(1));
		if (pid1 == 0)
			second_child_im(right->token, tree->pipe, old_head);
		(close(tree->pipe[0]), close(tree->pipe[1]));
		wait(NULL);
		wait(NULL);
	}

}

/*void	execute_cmds(t_tree *old_head, t_tree *tree)
{
	if (!tree)
		return ;
	if (tree->token->type == PIPE && tree->left && tree->left->token->type == PIPE)
	{
		if (pipe(tree->pipe) == -1)
			(ft_error("resource are unvalivable"), exit(1));
		execute_cmds(tree, tree->left);
		(close(tree->pipe[0]), close(tree->pipe[1]));
	}
	else if (tree->token->type == PIPE && !tree->right && tree->left && tree->left->token->type == WORD)
		first_child(tree->right->token, tree->pipe);
	if (tree->token->type == PIPE && tree->right && tree->right->token->type == PIPE)
	{
		if (pipe(tree->pipe) == -1)
			(ft_error("resource are unvalivable"), exit(1));
		execute_cmds(tree, tree->right);
		(close(tree->pipe[0]), close(tree->pipe[1]));
	}
	if (tree->token->type == PIPE && !tree->left && tree->right && tree->right->token->type == WORD)
		second_child(tree->right->token, tree->pipe);
	else if (tree->token->type == PIPE && tree->left->token->type == WORD && tree->right->token->type == WORD)
		execute_pipes(tree->left, tree->right, old_head, tree);
}*/
void	execute_cmds(t_tree *old_head, t_tree *tree)
{
	if (tree == NULL)
		return ;
	printf("heo %d %p %d\n",tree->token->type,tree->right,tree->left->token->type);
	if (tree->token->type == PIPE)
	{
		if (pipe(tree->pipe) == -1)
			(ft_error("resource are unvalivable"), exit(1));

		printf("heo %p %d \n",tree->left , tree->left->token->type );
		if (tree->left && tree->left->token->type == WORD)
		{
			dprintf(2, "n\n");
			if (tree->right && tree->right->token->type == WORD)
			{
				execute_pipes(tree->left, tree->right, old_head, tree);
				return ;
			}
			/*first_child_im(tree->left->token, tree->pipe, old_head);
			if (tree->right && tree->right->token != WORD)
				execute_cmds(tree, tree->right);*/
		}
		/*else
		{
			execute_cmds(old_head, tree->left);
			if (tree->right && tree->token->type == WORD)
				second_child_im(tree->right->token, tree->pipe, old_head);
			else
				execute_cmds(tree, tree->right);
		}*/
	}

}
void	close_pipes(t_tree *head)
{
	if (!head)
		return ;
	if (head->token->type == PIPE)
		close(head->pipe[0]), close(head->pipe[1]);
	close_pipes(head->left);
	close_pipes(head->right);
}

int	travel_tree(t_tree	*tree, t_env **env, t_gc **gc, int	status)
{
	int pipes[2];
	(void)status;
	(void)pipes;
	find_cmd(tree, env, gc);
	if (!tree)
		return (0);
	if (tree->token->type == WORD)
		run_single_cmd(tree->token);
	else
		execute_cmds(NULL, tree);
	close_pipes(tree);
	return (0);
}
