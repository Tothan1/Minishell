/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expender.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 19:00:41 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/21 17:09:52 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char *	expender(t_env *env, char *to_check)
{
	char *str;
	int		len;
	t_env	*find;

	find = find_in_env(env, to_check);
	if (find != NULL)
		printf("%s", find->content);
	len = ft_strlen(to_check);
	return (str);
}
