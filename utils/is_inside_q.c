#include "minishell_utils.h"

static int	check_quoted_q(char *str, int i)
{
	int	w;

	w = 0;
	while (i--)
		w += (str[i] == '\"');
	return (w % 2 != 0);
}

int	is_inside_q(char *str, int i)
{
	int	dq;
	int	sq;

	dq = 0;
	sq = 0;
	if (!str)
		return (0);
	while (i--)
	{
		dq += (str[i] == '\"');
		if (str[i] == '\'')
			sq += !check_quoted_q(str, i);
	}
	if (dq % 2 == 1 || sq % 2 == 1)
		return (1);
	return (0);
}
