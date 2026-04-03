/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_in_env.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:46:46 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/03 16:44:58 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	exec_command(t_command *command, t_env *env)
{
	char **path;
	char *full_path;
	int nb_tab_path;

	nb_tab_path = 0;
	while (ft_strncmp(env->Title[nb_tab_path], "PATH", 4))
		nb_tab_path++;
	path = ft_split(env->content[nb_tab_path], ':');
	if (access(command->command, X_OK) == 0)
		execve(command->command, command->options, env);
	while (path[nb_tab_path] != NULL)
	{
		full_path = ft_strjoin3(path[nb_tab_path], "/", command->command);
		if (access(full_path, X_OK) == 0)
			execve(full_path, command->options, env);
		nb_tab_path++;
		free(full_path);
	}
	// msg_error = ft_strjoin(command->options[0], ": command not found\n");
	ft_free_tab(command->options);
	ft_free_tab(path);
	// error_command(msg_error, 127);
}