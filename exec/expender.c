/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expender.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 19:00:41 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/08 19:27:56 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	expender(t_env *env, char *to_check)
{
	int len;

	len = 0;
	while (env != NULL)
	{
		if(ft_strncmp(env->Title, to_check, ft_strlen(env->Title)) == 0)
		{
			printf("%s", env->content);
			len = ft_strlen(env->Title);
			break;
		}
		// printf("expender:%d\n", to_check[0]);
		env = env->next;
	}
	return (len);
}
