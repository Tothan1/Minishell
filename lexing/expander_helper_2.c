/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_helper_2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 16:31:12 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/14 16:34:56 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

//free str1, and change it to str2 which is not free'd
void	ft_str_replace(char *str1, char *str2)
{
	free(str1);
	str1 = str2;
}

int	ft_is_valid_name_char(char c)
{
	if (ft_isalnum(c) || c == '_')
		return (1);
	return (0);
}

int	ft_var_name_len(char *line)
{
	int	i;

	i = 0;
	while (line[i] && ft_is_valid_name_char(line[i]))
		i++;
	return (i);
}

char	*ft_str_append(char *s1, char *s2)
{
	char	*res;

	res = ft_strjoin(s1, s2);
	free(s1);
	free(s2);
	if (!res)
		return (NULL);
	return (res);
}
