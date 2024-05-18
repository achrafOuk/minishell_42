/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_memory.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 18:02:08 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/18 18:08:50 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLEAN_MEMORY_H
# define CLEAN_MEMORY_H

# include <stdlib.h>
# include "../tokenizer/tokenizer.h"
# include "../parser/parser.h"

void	free_tokens(t_token *tokens);
void	free_str(char *str);
void	free_2d(char **str);
void	free_cmd(t_cmd **cmd);
#endif