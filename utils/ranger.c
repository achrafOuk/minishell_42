#include "minishell_utils.h"

void	re_order(t_env **env)
{
	int		i;
	int		swaped;
	t_env	*en;
	t_env	*tmp;

	en = *env;
	tmp = en;
	swaped = 1;
	if (!env || !*env)
		return ;
	while (swaped)
	{
		en = tmp;
		swaped = 0;
		while (en->next)
		{
			if (ft_strncmp(en->en, en->next->en) > 0)
			{
				ft_swap(&en->en, &en->next->en);
				swaped = 1;
			}
			en = en->next;
		}
	}
}
