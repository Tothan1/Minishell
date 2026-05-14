/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 18:13:36 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/14 20:14:27 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	event_not_found(char **verif, int j, t_data *data)
{
	char	*join_global;

	if (ft_strchr(verif[j], '!') != NULL)
	{
		join_global = ft_strjoin(ft_strchr(verif[j], '!'), ": event not found");
		if (!join_global)
			return (1);
		msg_error(NULL, join_global);
		free(join_global);
		data->error_status = 0;
		return (1);
	}
	else
		return (0);
}

int	invalid_option(char **verif, int j, t_data *data, char *command)
{
	char	*join_global;
	char	*dup;

	if (verif[j][0] == '-')
	{
		dup = ft_substr(&verif[j][1], 0, 1);
		if (!dup)
			return (1);
		join_global = ft_strjoin3("-", dup, ": invalid option");
		if (!join_global)
			return (free(dup), 1);
		free(dup);
		msg_error(command, join_global);
		free(join_global);
		data->error_status = 2;
		return (1);
	}
	else
		return (0);
}

int	error_export(char **verif, int j, t_data *data)
{
	char	*join_global;
	char	*join_input_user;

	join_input_user = ft_strjoin3("`", verif[j], "'");
	if (!join_input_user)
		return (1);
	join_global = ft_strjoin(join_input_user, ": not a valid identifier");
	if (!join_global)
		return (free(join_input_user), 1);
	free(join_input_user);
	msg_error("export", join_global);
	free(join_global);
	data->error_status = 1;
	return (1);
}

int	parsing_export(char **verif, int j, t_data *data)
{
	int	i;

	i = 1;
	if (event_not_found(verif, j, data) == 1)
		return (1);
	if (invalid_option(verif, j, data, "export") == 1)
		return (1);
	if (!ft_isalpha(verif[j][0]) && verif[j][0] != '_')
		return (error_export(verif, j, data));
	else if (ft_strchr(verif[j], '=') == NULL)
		return (1);
	else
	{
		while ((ft_isalpha(verif[j][i]) == 1 || verif[j][i] == '_'
				|| ft_isdigit(verif[j][i]) == 1 || (verif[j][i] == '+'
					&& verif[j][i + 1] == '=')) && verif[j][i] != '=')
			i++;
		if (verif[j][i] != '=')
			return (error_export(verif, j, data));
	}
	return (0);
}
