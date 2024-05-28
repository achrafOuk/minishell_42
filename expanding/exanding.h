/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exanding.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/19 14:59:31 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/27 20:42:52 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXANDING_H
# define EXANDING_H

# include "../minishell.h"

typedef struct s_exanding
{
	char	*result;
	char	*substr;
	char	*expand;
	int		start;
	int		end;
	int		i;

}	t_exanding;

char	*find_value(t_exanding *expanders, char	*name);
char	*resplace_expading(char *exp, int isHereDoc, t_gc **gc, t_env **env);
char	*replace_value(char *expading);
void	init_expanding_data(t_exanding *t_expand);
int		is_valid_expander(char *expading);
char	*remove_quotes(char	*str, t_gc **gc);
int		is_quote(char c);
#endif
