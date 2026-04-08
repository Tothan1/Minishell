/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec1.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 16:55:18 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/03/23 18:50:17 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
void	redirection(char **envp)
{
	if()
}
*/

void	exec_command(char *av, char **envp, char *msg_error)
{
	char	**path;
	char	**argv;
	char	*full_path;
	int		nb_tab_path;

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