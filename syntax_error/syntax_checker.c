#include "syntax_error.h"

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

int	first_check(t_token **tokens, int *n)
{
	t_token	*toks;

	*n = 0;
	if (!*tokens || !tokens)
		return (0);
	toks = *tokens;
	if (is_between(toks->type, 0, 6, 9))
		return (-1);
	else if (is_between(toks->type, 0, 2, 5) && !(*tokens)->next)
		return (-1);
	if (!(*tokens)->next)
		return (1);
	return (2);
}

int	is_syntax_error(t_token **tokens)
{
	t_token	*toks;
	int		errs;

	if (first_check(tokens, &errs) != 2)
		return (first_check(tokens, &errs) < 0);
	toks = (*tokens)->next;
	while (toks->next)
	{
		if (toks->type == OPEN_BRAC)
			errs += (is_between(toks->next->type, 0, 5, 9));
		else if (toks->type == PIPE && toks->prev->type != CLOSED_BRAC)
			errs += (is_between(toks->next->type, toks->prev->type, 7, 9));
		else if (is_between(toks->type, 0, 2, 3))
			errs += (is_between(0, toks->next->type, 2, 10));
		else if (toks->type == HERE_DOC)
			errs += (is_between(toks->next->type, 0, 2, 10));
		else if (toks->type == APPEND)
			errs += (is_between(toks->next->type, 0, 2, 10));
		else if (toks->type == AND && toks->prev->type != CLOSED_BRAC)
			errs += (is_between(toks->next->type, toks->prev->type, 8, 9));
		else if (toks->type == OR && toks->prev->type != CLOSED_BRAC)
			errs += (is_between(toks->next->type, toks->prev->type, 8, 9));
		toks = toks->next;
	}
	return (is_between(toks->type, 0, 2, 8) + errs);
}

int	check_unclosed(char	*str)
{
	int		i;
	char	c;

	i = -1;
	while (str[++i])
	{
		if (str[i] == 39 || str[i] == 34)
		{
			c = str[i++];
			while (str[i] != c && str[i])
				i++;
			if (str[i] != c)
				return (0);
		}
		else if (str[i] == '(')
		{
			i++;
			while (str[i] != ')' && str[i])
				i++;
			if (str[i] != ')')
				return (0);
		}
		else if (str[i] == ')')
			return (0);
	}
	return (1);
}
