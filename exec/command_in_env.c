/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_in_env.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:46:46 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/03/24 14:47:01 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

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
	error_command(msg_error, 127);
}