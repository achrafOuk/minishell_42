/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_memory.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 18:02:08 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/23 15:56:35 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLEAN_MEMORY_H
# define CLEAN_MEMORY_H

#include "../minishell.h"

void	*su_malloc(int size, t_gc **gc);
void	clean_all_memory(t_gc **garb);

#endif