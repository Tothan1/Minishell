/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in_commands.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 16:55:18 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/20 12:41:59 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	command_cd(char *path, t_data *data)
{
	if (path == NULL)
	{
		if (find_in_env(data->env, "HOME") != NULL)
			path = find_in_env(data->env, "HOME")->content;
		else
			msg_error("cd", "HOME not set");
	}
	if (path != NULL && chdir(path) != 0)
		msg_error("cd", "No such file or directory");
	// chdir(path);
}

void	command_echo(t_input *input, char **print, t_data *data)
{
	int	j;

	j = 0;
	if (input->options[1] && ft_strncmp(input->options[1], "-n", ft_strlen(input->options[1])) == 0)
	{
		//printf("no nl\n");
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

void	command_pwd(void)
{
	char	cwd[PATH_MAX];

	getcwd(cwd, sizeof(cwd));
	printf("%s", cwd);
}
