/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec1.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 16:55:18 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/03/24 11:30:28 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	redirection(t_command input, char **envp)
{
	if(search_in_env)
		exec_command();
	else if (input.command == "echo")
		command_echo(input);
	else if (input.command == "exit")
		ft_exit(1, command->utils.line);
}
void	command_echo(t_command command)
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
			write(command.output, &command.options[0][i],1);
			i++;
		}
		j++;
	}
}

void	exec_command(char *av, char **envp, char *msg_error)
{
	char **path;
	char **argv;
	char *full_path;
	int nb_tab_path;

	nb_tab_path = 0;
	while (ft_strncmp(envp[nb_tab_path], "PATH=", 5))
		nb_tab_path++;
	path = ft_split(&envp[nb_tab_path][5], ':');
	nb_tab_path = 0;
	argv = ft_split(av, ' ');
	if (access(argv[0], X_OK) == 0)
		execve(argv[0], argv, envp);
	while (path[nb_tab_path] != NULL)
	{
		full_path = ft_strjoin3(path[nb_tab_path], "/", argv[0]);
		if (access(full_path, X_OK) == 0)
			execve(full_path, argv, envp);
		nb_tab_path++;
		free(full_path);
	}
	msg_error = ft_strjoin(argv[0], ": command not found\n");
	ft_free_tab(argv);
	ft_free_tab(path);
	error(msg_error, 127);
}