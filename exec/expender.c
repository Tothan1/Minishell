/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expender.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 19:00:41 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/27 13:19:55 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static int	ft_if_expender(t_env *env, char *to_check)
{
	if (find_in_env(env, to_check) != NULL
		&& ft_strlen(find_in_env(env, to_check)->title)
		== ft_strlen(to_check))
		return (1);
	else
		return (0);
}

char	*expender(t_env *env, char *str)
{
	int		i;
	char	*expand;
	char	*to_check;

	i = 0;
	while (str[i] != '$')
		i++;
	expand = ft_substr(str, 0, i);
	while (str[i])
	{
		if (str[i] == '$')
		{
			to_check = ft_substr(str, i + 1, ft_var_name_len(&str[i + 1]));
			if (ft_if_expender(env, to_check))
				expand = ft_str_append(ft_substr(expand, 0, strlen(expand)),
						ft_strdup(find_in_env(env, to_check)->content));
			free(to_check);
			i += ft_var_name_len(&str[i + 1]) + 1;
		}
		else
		{
			expand = ft_str_append(expand, ft_substr(str, i, 1));
			i++;
		}
	}
	return (free(str), expand);
}
