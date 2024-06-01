/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_between.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 16:04:17 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/18 16:04:20 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_between(int num1, int num2, int min, int max)
{
	if (num2 && num1)
		return ((num1 >= min && num1 <= max) || (num2 >= min && num2 <= max));
	else if (num1 && (num2 == 0))
		return (num1 >= min && num1 <= max);
	else if ((num1 == 0) && num2)
		return (num2 >= min && num2 <= max);
	else
		return (0);
}
