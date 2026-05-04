/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in_commands.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 16:55:18 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/04 14:39:26 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	command_cd(char *path, t_data *data)
{
	char	*join;
	char	new_cwd[PATH_MAX];

	join = ft_strjoin("cd: ", path);
	if (path == NULL || (path[0] == '~' && path[1] == '\0'))
	{
		if (find_in_env(data->env, "HOME") != NULL)
			path = find_in_env(data->env, "HOME")->content;
		else
			msg_error("cd", "HOME not set");
	}
	else if (path != NULL && chdir(path) != 0)
	{
		data->error_status = 1;
		msg_error(join, "No such file or directory");
	}
	else
	{
		if (find_in_env(data->env, "OLDPWD") != NULL)
		{
			free(find_in_env(data->env, "OLDPWD")->content);
			find_in_env(data->env, "OLDPWD")->content = ft_strdup(data->pwd);
		}
		getcwd(new_cwd, sizeof(new_cwd));
		if (find_in_env(data->env, "PWD") != NULL)
		{
			free(find_in_env(data->env, "PWD")->content);
			find_in_env(data->env, "PWD")->content = ft_strdup(new_cwd);
		}
	}
	free(join);
}

void	command_echo(t_input *input, char **print, t_data *data)
{
	int	j;

	j = 0;
	if (input->options[1] && ft_strncmp(input->options[1],
			"-n", 2) == 0 && ft_strlen(input->options[1]) == 2)
	{
		data->new_line = 0;
		j++;
	}
	while (print[j] != NULL)
	{
		ft_putstr_fd(print[j], 1);
		j++;
		if (print[j])
			ft_putchar_fd(' ', 1);
	}
}
