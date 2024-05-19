/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/04 14:30:21 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/19 17:19:09 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void f()
{
	system("leaks a.out");
}

void	print_tree(t_tree *tree)
{
	if (tree == NULL)
	{
		return ;
	}
	print_tree(tree->left);
	printf("token:%s\n", tree->token.str);
	print_tree(tree->right);
}

void	show_tree(t_tree *tree, int level)
{
	if (tree == NULL)
		return ;
	level+= 10;
	show_tree(tree->left, level);
	int i = 0;
	while (i < level)
	{
		printf(" ");
		i++;
	}
	printf("%s\n", tree->token.str);
	show_tree(tree->right, level);
}

void print_list(t_token *tokens)
{
	while (tokens)
	{
		printf("%s %d\n", tokens->str, tokens->index);
		tokens = tokens->next;
	}
}

void	show_cmds(t_cmd *cmds)
{
	int	i;

	i = 0;
	if (!cmds)
		return ;
	while (cmds)
	{
		i = 0;
		printf("SEPARATOR: {%d}\n", cmds->type);
		printf("CMDS: [");
		while (cmds->str && cmds->str[i])
			printf(" %s ,", cmds->str[i++]);
		printf("]\n");
		printf("REDIRECTIONS: [");
		while (cmds->redirections)
		{
			printf("{%s , %d} - ", cmds->redirections->file_name, cmds->redirections->token);
			cmds->redirections = cmds->redirections->next;
		}
		printf("]\n\n=============\n\n");
		cmds = cmds->next;
	}
}

int	main(int argc, char **argv, char **env)
{
	char	*msg;
	char	*input;
	t_token	*tokens;
	t_tree	*tree;
	t_env	*exp;
	t_cmd	*cmds;

	msg = "aoukouho@minishell$ ";
	exp = dup_env(env);
	re_order(exp);
	env_print(&exp);
	input = readline(msg);
	while (input)
	{
		add_history(input);
		if (!closed_quotes(input) && !closed_paranthesis(input))
		{
			tokens = get_tokens(input);
			if (is_syntax_error(&tokens))
				(write(2, "syntax error\n", 14));
			else
			{
				cmds = parse_tokens(&tokens);
				// if (cmds && cmds->str && cmds->str[0])
				// 	export_func(exp, cmds->str);
				// env_print(exp);
				free_tokens(tokens);
			}
		}
		else
			(write(2, "syntex error\n", 14));
		free(input);
		input = readline(msg);
	}
	return 0;
}
