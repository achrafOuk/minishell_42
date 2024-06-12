#include "../minishell.h"

int	ft_2dlen(char **arr)
{
	int	i;
	int	c;

	i = 0;
	c = 0;
	if (!arr || !arr[0])
		return (0);
	while (arr[i])
	{
		if (ft_strlen(arr[i]) > 0)
			c++;
		i++;
	}
	return (c);
}
