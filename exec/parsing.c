/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 18:13:36 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/14 18:58:01 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	error_export(char **verif, int j)
{
	char	*join_global;
	char	*join_input_user;

	join_input_user = ft_strjoin3("`", verif[j], "'");
	join_global = ft_strjoin(join_input_user, ": not a valid identifier");
	free(join_input_user);
	msg_error("export", join_global);
	free(join_global);
	return (1);
}
int	parsing_export(char **verif, int j)
{
	int	i;

	i = 1;
	if (ft_isalpha(verif[j][0]) == 0 && verif[j][0] != '_')
		return (error_export(verif, j));
	else
	{
		while ((ft_isalpha(verif[j][i]) == 1 || verif[j][i] == '_'
				|| ft_isdigit(verif[j][i]) == 1) && verif[j][i] != '=')
			i++;
		if (verif[j][i] != '=')
			return (error_export(verif, j));
	}
	return (0);
}
