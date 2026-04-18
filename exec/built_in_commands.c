/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in_commands.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 16:55:18 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/18 14:27:00 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	command_cd(char *path, t_data *data)
{
	char	*join;

	if (path == NULL || (path[0] == '~' && path[1] == '\0'))
	{
		if (find_in_env(data->env, "HOME") != NULL)
			path = find_in_env(data->env, "HOME")->content;
		else
			msg_error("cd", "HOME not set");
	}
	join = ft_strjoin("cd: ", path);
	if (path != NULL && chdir(path) != 0)
		msg_error(join, "No such file or directory");
	free(join);
}

void	command_echo(t_input *input, char **print, t_data *data)
{
	int	j;

	j = 0;
	if (ft_strncmp(input->options[0], "-n", 2) == 0)
		data->new_line = 0;
	while (print[j] != NULL)
	{
		ft_putstr_fd(print[j], 1);
		j++;
		if (print[j])
			ft_putchar_fd(' ', 1);
	}
}

void	command_pwd(void)
{
	char	cwd[PATH_MAX];

	getcwd(cwd, sizeof(cwd));
	printf("%s", cwd);
}
