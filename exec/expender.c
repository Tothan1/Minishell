/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expender.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 19:00:41 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/21 20:05:56 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*expender(t_env *env, char *str)
{
	int		i;
	char	*expand;
	char	*to_check;

	i = 0;
	printf("entera\n");
	while (str[i] != '$')
		i++;
	expand = ft_substr(str, 0, i);
	while (str[i])
	{
		if (str[i] == '$')
		{
			to_check = ft_substr(str, i + 1, ft_var_name_len(&str[i + 1]));
			if (find_in_env(env, to_check) != NULL && ft_strlen(find_in_env(env, to_check)->title) == ft_strlen(to_check))
			{
				printf("to_check%s\n", to_check);
				expand = ft_str_append(ft_substr(expand, 0, strlen(expand)), ft_strdup(find_in_env(env, to_check)->content));
				free(to_check);
			}
			i += ft_var_name_len(&str[i + 1]) + 1;
		}
		else
		{
			expand = ft_str_append(expand, ft_substr(str, i, 1));
			i++;
		}
	}
	expand = ft_str_append(expand, ft_strdup("\n"));
	free (str);
	return(expand);
}
