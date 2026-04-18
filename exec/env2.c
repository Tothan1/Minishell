/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:46:46 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/18 19:02:19 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	**struct_to_array(t_env *env)
{
	char	**envp;
	int		a;
	int		len;

	a = 0;
	len = lstsize(env);
	envp = (char **)malloc(sizeof(char *) * (len + 1));
	if (envp == NULL)
		return (NULL);
	while (env->previous != NULL)
		env = env->previous;
	while (a < len)
	{
		envp[a] = ft_strjoin3(env->Title, "=", env->content);
		a++;
		env = env->next;
	}
	envp[a] = NULL;
	return (envp);
}
void	exec_command(char *path, char **options, char **envp, t_input *command)
{
	if(access(path, F_OK) == 0)
	{
		if (access(path, X_OK) == 0)
			execve(path, options, envp);
		else
		{
			free(path);
			error_exec(command, "Permission denied", 126);
		}
	}
}
void	command_in_env(t_input *command, t_env *env)
{
	char	**path;
	char	**envp;
	char	*full_path;
	int		nb_tab_path;

	envp = struct_to_array(env);
	nb_tab_path = 0;
	exec_command(ft_strdup(command->options[0]) , command->options, envp, command);
	while (env->index <= lstsize(env) && ft_strncmp(env->Title, "PATH", 4) != 0)
		env = env->next;
	if (env == NULL || ft_strncmp(env->Title, "PATH", 4) != 0)
		error_exec(command, "No such file or directory", 127);
	path = ft_split(env->content, ':');
	while (path[nb_tab_path] != NULL)
	{
		full_path = ft_strjoin3(path[nb_tab_path], "/", command->options[0]);
		exec_command(full_path, command->options, envp, command);
		nb_tab_path++;
		free(full_path);
	}
	ft_free_tab(path);
	ft_free_tab(envp);
	error_exec(command, "command not found", 127);
}
