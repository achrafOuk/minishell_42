#include "../minishell.h"

t_cmd	*create_token_cmd(t_token *token)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(struct s_cmd));
	if (!cmd)
		return (0);
	cmd->str = NULL;
	cmd->type = token->type;
	cmd->redirections = NULL;
	cmd->next = NULL;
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

char	**get_args(t_token **token)
{
	t_token	*toks;
	char	**res;
	int		i;

	i = 0;
	if (!*token || !token)
		return (0);
	toks = *token;
	res = malloc((count_args(&toks) + 2) * sizeof(char *));
	if (!res)
		return (0);
	res[i++] = ft_strdup(toks->str);
	toks = toks->next;
	while (toks && !is_between(toks->type, 0, 6, 8))
	{
		if ((toks->prev->type < 2) && (!is_between(toks->type, 0, 2, 5)))
			res[i++] = ft_strdup(toks->str);
		toks = toks->next;
	}
	res[i] = 0;
	return (res);
}

t_redirection	*create_rid(t_token *token)
{
	t_redirection	*red;

	if (!token)
		return (0);
	red = malloc(sizeof(struct s_redirection));
	red->file_name = ft_strdup(token->next->str);
	red->token = token->type;
	red->next = NULL;
	return (red);
}

t_cmd	*parse_tokens(t_token **tokens)
{
	t_cmd			*cmds;
	t_cmd			*tmp;
	t_token			*toks;

	if (!*tokens || !tokens)
		return (0);
	toks = (*tokens);
	cmds = create_token_cmd(toks);
	tmp = cmds;
	while (toks)
	{
		tmp->str = get_args(&toks);
		while (toks && (toks->type < 6 || toks->type > 8))
		{
			if (toks->type >= 2 && toks->type <= 5)
				lst_add_back_red(&tmp->redirections, create_rid(toks));
			toks = toks->next;
		}
		if (toks)
		{
			lst_add_back_cmd(&tmp, create_token_cmd(toks));
			toks = toks->next;
		}
		tmp = tmp->next;
	}
	return (cmds);
}
