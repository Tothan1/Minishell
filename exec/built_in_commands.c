/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in_commands.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 16:55:18 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/08 17:22:47 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	command_cd(char *path)
{
	// printf("%s", path);
	if(chdir(path) != 0)
		error_command(ft_strjoin3("cd: ", path, ": No such file or directory"), 1);
	
	// chdir(path);
	}

void	command_echo(t_input *input, char **print)
{
	int	j;
	t_input	*nul;
	
	j = 0;
	nul = input;
	input = nul;
	//if (ft_strncmp(input->options [0], "-n", 2) == 0)
	//	input->utils->new_line = 0;

	while (print[j] != NULL)
	{
		ft_putstr_fd(print[j], 1);
		j++;
		if (!print[j])
			break;
		ft_putstr_fd(" ", 1);
	}
}

void command_pwd(void)
{
	char cwd[PATH_MAX];
	getcwd(cwd, sizeof(cwd));
	printf("%s", cwd);
}
/* void	command_echo(t_input command)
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
