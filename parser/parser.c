/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 16:56:59 by aerrfig           #+#    #+#             */
/*   Updated: 2024/07/11 10:28:34 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_cmd	*create_token_cmd(int type, t_gc **gc)
{
	t_cmd	*cmd;

	cmd = su_malloc(sizeof(struct s_cmd), gc);
	if (!cmd)
		return (0);
	cmd->str = NULL;
	if (type >= PIPE && type <= OPEN_BRAC)
		cmd->type = type;
	else
		cmd->type = WORD;
	cmd->redirections = NULL;
	cmd->next = NULL;
	cmd->prev = NULL;
	cmd->is_visited = 0;
	cmd->index = 0;
	return (cmd);
}

int	count_args(t_token **token)
{
	t_token	*tok;
	int		count;

	count = 0;
	if (!*token || !token)
		return (0);
	if ((*token)->next)
		tok = (*token)->next;
	else
		return (1);
	while (tok && !is_between(tok->type, 0, 6, 8))
	{
		count += (tok->prev->type < 2) && (!is_between(tok->type, 0, 2, 5));
		tok = tok->next;
	}
	return (count);
}

char	**get_args(t_token **token, t_gc **gc)
{
	t_token	*toks;
	char	**res;
	int		i;

	i = 0;
	if (!*token || !token)
		return (0);
	toks = *token;
	res = su_malloc((count_args(&toks) + 2) * sizeof(char *), gc);
	if (!res)
		return (0);
	if (toks->type < 2)
		res[i++] = ft_strdup(toks->str, gc);
	toks = toks->next;
	while (toks && !is_between(toks->type, 0, 6, 10))
	{
		if ((toks->prev->type < 2) && (!is_between(toks->type, 0, 2, 10)))
			res[i++] = ft_strdup(toks->str, gc);
		toks = toks->next;
	}
	res[i] = 0;
	return (res);
}

t_redirection	*create_rid(t_token *token, t_gc **gc)
{
	t_redirection	*red;

	if (!token)
		return (0);
	red = su_malloc(sizeof(struct s_redirection), gc);
	if (!red)
		return (0);
	red->file_name = ft_strdup(token->next->str, gc);
	red->token = token->type;
	red->next = NULL;
	return (red);
}

void	parse_tokens_red(t_token **tokens, t_cmd *tmp, t_gc **gc)
{
	t_token	*toks;

	toks = *tokens;
	while (toks->next && (toks->type < 6))
	{
		if (toks->type >= 2 && toks->type <= 5)
			lst_add_back_red(&tmp->redirections, create_rid(toks, gc));
		toks = toks->next;
	}
	if (toks->type > 2)
		lst_add_back_cmd(&tmp, create_token_cmd(toks->type, gc));
	*tokens = toks;
}

t_cmd	*parse_token(t_token **tokens, t_gc **gc)
{
	t_cmd			*cmds;
	t_cmd			*tmp;
	t_token			*toks;

	if (!*tokens || !tokens)
		return (0);
	toks = (*tokens);
	cmds = create_token_cmd(-1, gc);
	tmp = cmds;
	while (toks)
	{
		if (toks->type > 5)
			lst_add_back_cmd(&tmp, create_token_cmd(toks->type, gc));
		else
		{
			lst_add_back_cmd(&tmp, create_token_cmd(toks->type, gc));
			tmp = tmp->next;
			tmp->str = get_args(&toks, gc);
			parse_tokens_red(&toks, tmp, gc);
		}
		tmp = tmp->next;
		toks = toks->next;
	}
	return (cmds->next);
}
