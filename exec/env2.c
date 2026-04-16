/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:46:46 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/16 16:16:37 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	command_in_env(t_input *command, t_env *env)
{
	char	**path;
	char	*full_path;
	int		nb_tab_path;

	// set_signal_action(1);
	nb_tab_path = 0;
	if (access(command->options[0], X_OK) == 0)
		execve(command->options[0], command->options, NULL);
	while (env != NULL && env->index <= lstsize(env) && ft_strncmp(env->Title,
			"PATH", 4) != 0)
		env = env->next;
	if (env == NULL || ft_strncmp(env->Title, "PATH", 4) != 0)
		error_exec(command, "No such file or directory", 127);
	path = ft_split(env->content, ':');
	while (path[nb_tab_path] != NULL)
	{
		full_path = ft_strjoin3(path[nb_tab_path], "/", command->options[0]);
		if (access(full_path, X_OK) == 0)
			execve(full_path, command->options, NULL);
		nb_tab_path++;
		free(full_path);
	}
	ft_free_tab(path);
	error_exec(command, "command not found", 127);
}
