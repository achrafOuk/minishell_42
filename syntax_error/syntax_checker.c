#include "syntax_error.h"

int	is_between(int num1, int num2, int min, int max)
{
	if (num2 && num1)
		return ((num1 >= min && num1 <= max) || (num2 >= min && num2 <= max));
	else
		return (num1 >= min && num1 <= max);
}

int	is_syntax_error(t_token **tokens)
{
	t_token	*toks;

	if (!*tokens || !tokens)
		return (0);
	if (!(*tokens)->next)
		return (is_between((*tokens)->type, 0, 2, 10));
	toks = (*tokens)->next;
	while (toks->next)
	{
		if (toks->type == OPEN_BRAC && is_between(toks->next->type, toks->prev->type, 6, 9))
			return (1);
		else if (toks->type == PIPE && is_between(toks->next->type, toks->prev->type, 7, 9))
			return (1);
		else if ((is_between(toks->type, 2, 2, 3)) && (is_between(toks->next->type, toks->prev->type, 7, 9)
			|| toks->next->type == 5))
			return (1);
		else if (toks->type == HERE_DOC && is_between(toks->next->type, toks->prev->type, 2, 9))
			return (1);
		else if (toks->type == APPEND && is_between(toks->next->type, toks->prev->type, 7, 9))
			return (1);
		else if (toks->type == AND && is_between(toks->next->type, toks->prev->type, 8, 9))
			return (1);
		else if (toks->type == OR && is_between(toks->next->type, toks->prev->type, 8, 9))
			return (1);
		toks = toks->next;
	}
	return (is_between(toks->type, 0, 2, 10) && toks->type != 9);
}

int	check_unclosed(char	*str)
{
	int		i;
	char	c;

	i = 0;
	while (str[i])
	{
		if (str[i] == 39 || str[i] == 34)
		{
			c = str[i];
			i++;
			while (str[i] != c && str[i])
				i++;
			if (str[i] != c)
				return (0);
		}
		i++;
	}
	return (1);
}
