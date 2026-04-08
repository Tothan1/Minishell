/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_in_env.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:46:46 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/08 17:29:48 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	exec_command(t_input *command, t_env *env)
{
	char *msg_error;
	char **path;
	char *full_path;
	int nb_tab_path;

	nb_tab_path = 0;
	while (ft_strncmp(env->Title, "PATH", 4) != 0)
		env = env->next;
	path = ft_split(env->content, ':');
	if (access(command->options[0], X_OK) == 0)
		execve(command->options[0], command->options, NULL);
	while (path[nb_tab_path] != NULL)
	{
		full_path = ft_strjoin3(path[nb_tab_path], "/", command->options[0]);
		if (access(full_path, X_OK) == 0)
			execve(full_path, command->options, NULL);
		nb_tab_path++;
		free(full_path);
	}

	msg_error = ft_strjoin(command->options[0], ": command not found\n");
	ft_free_tab(command->options);
	ft_free_tab(path);
	error_command(msg_error, 127);
}