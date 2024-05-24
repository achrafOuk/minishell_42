#include "minishell_utils.h"

char	*ft_strjoin(char *s1, char *s2, t_gc **gc)
{
	if (s1 && *s1 && (freed == 1 || freed == 3))
	{
		free(*s1);
		*s1 = NULL;
	}
	if (s2 && *s2 && (freed > 1))
	{
		free(*s2);
		*s2 = NULL;
	}
	return (NULL);
}

char	*ft_strjoin(char *s1, char *s2, t_gc **gc)
{
	char	*res;
	int		i;
	int		j;

	i = -1;
	j = 0;
	if (!s1)
		return (ft_strdup(s2, gc));
	if (!s2)
		return (ft_strdup(s1, gc));
	res = su_malloc(ft_strlen(s1) + ft_strlen(s2) + 1, gc);
	if (!res)
		return (NULL);
	while (s1[++i])
		res[i] = s1[i];
	while (s2[j])
	{
		res[i + j] = s2[j];
		j++;
	}
	res[i + j] = 0;
	return (res);
}
