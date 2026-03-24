/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in_commands.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 16:55:18 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/03/24 16:49:06 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	command_cd(char *path)
{
	if(chdir(path) != 0)
		error_command("No such file or directory", 1);
}

void	command_env_and_echo(t_command *command, char **print)
{
	int	i;
	int	j;

	j = 0;

	if (command->command == "echo" && command->options [0] == "-n")
		command->utils.new_line = 0;

	while (print[j] != NULL)
	{
		i = 0;
		while (print[j][i])
		{
			write(command->output, &print[j][i],1);
			i++;
		}
		j++;
	}
}

/* void	command_echo(t_command command)
{
	int	i;
	int	j;

	j = 0;
	if (command.options [0] == "-n")
		command->utils.new_line = 0;

	while (command.options[j] != NULL)
	{
		i = 0;
		while (command.options[j][i])
		{
			write(command.output, &command.options[j][i],1);
			i++;
		}
		j++;
	}
} */
