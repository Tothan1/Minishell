/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 14:47:35 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/14 19:45:00 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	command_pwd(char *pwd)
{
	if (pwd)
	{
		printf("%s", pwd);
		return (1);
	}
	else
	{
		msg_error(NULL, ": current directory does not exist");
		return (0);
	}
}

void	redirection_in_child_process(t_data *data)
{
	int	nothing;

	nothing = 1;
	if (!data->current->options)
		ft_nothing(0, NULL);
	else if (ft_strncmp(data->current->options[0], "echo", 4) == 0
		&& ft_strlen(data->current->options[0]) == 4)
		command_echo(data->current, &data->current->options[1], data);
	else if (ft_strncmp(data->current->options[0], "env", 3) == 0
		&& ft_strlen(data->current->options[0]) == 3)
		print_env(data->env);
	else if (ft_strncmp(data->current->options[0], "pwd", 3) == 0
		&& ft_strlen(data->current->options[0]) == 3)
		nothing = command_pwd(data->pwd);
	else if (command_parent(data))
		redirection(data);
	else if (ft_strlen(data->current->options[0]) == 1
		&& (ft_strncmp(data->current->options[0], ":", 1) == 0
			|| ft_strncmp(data->current->options[0], "!", 1) == 0))
		nothing = 0;
	else
		command_in_env(data->current, data->env, data);
	if (!command_parent(data) && data->new_line == 1 && nothing == 1)
		printf("\n");
}

void	redirection(t_data *data)
{
	if (ft_strncmp(data->current->options[0], "cd", 2) == 0
		&& ft_strlen(data->current->options[0]) == 2)
		command_cd(data->current->options[1], data);
	else if (ft_strncmp(data->current->options[0], "export", 6) == 0
		&& ft_strlen(data->current->options[0]) == 6)
		build_or_add_env(&data->current->options[1], &data->env, data);
	else if (ft_strncmp(data->current->options[0], "unset", 5) == 0
		&& ft_strlen(data->current->options[0]) == 5)
		remove_env(data, &data->env, &data->current->options[1]);
	else if (ft_strncmp(data->current->options[0], "exit", 4) == 0
		&& ft_strlen(data->current->options[0]) == 4)
		parsing_exit(data->current, data);
}
