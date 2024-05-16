/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:28:05 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/16 15:36:56 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	is_a_valid_option(char *str)
{
	int i;

	if (str[0] != '-' || str[1] != 'n')
		return (0);
	i = 2;
	while (str[i])
	{
		if (str[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

int echo(char **input)
{

	int has_newline;
	int i;

	has_newline = 1;
	i = 0;
	while (input && input[i] && is_a_valid_option(input[i]))
	{
		has_newline = 0;
		i++;
	}
	while (input && input[i])
	{
		printf("%s",input[i] );
		if (input [i + 1])
		{
			printf(" ");
		}
		i++;
	}
	if (has_newline && i != 1)
	{
		printf("\n");
	}
	return (1);
}