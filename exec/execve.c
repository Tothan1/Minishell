/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execve.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:46:46 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/14 23:02:08 by lverschu         ###   ########.fr       */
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
		envp[a] = ft_strjoin3(env->title, "=", env->content);
		if (!envp[a])
			return (ft_free_tab(envp), NULL);
		a++;
		env = env->next;
	}
	envp[a] = NULL;
	return (envp);
}

void	exec_command(char *path, char **envp, t_data *data, char *to_free)
{
	struct stat	st;

	if (access(path, F_OK) == 0)
	{
		if (stat(path, &st) == 0 && S_ISDIR(st.st_mode) != 0)
		{
			free(path);
			ft_free_tab(envp);
			error_exec("Is a directory", 126, data);
		}
		else if (access(path, X_OK) == 0)
			execve(path, data->current->options, envp);
		else
		{
			free(path);
			ft_free_tab(envp);
			error_exec("Permission denied", 126, data);
		}
	}
	if (!to_free)
		free(path);
}

void	command_in_env(t_input *command, t_env *env, t_data *data)
{
	char	**path;
	char	**envp;
	char	*full_path;
	int		nb_tab_path;

	envp = struct_to_array(env);
	nb_tab_path = 0;
	if (ft_strchr(command->options[0], '/'))
		exec_command(ft_strdup(command->options[0]), envp, data, NULL);
	if (find_in_env(env, "PATH") == NULL || command->options[0][0] == '/')
	{
		ft_free_tab(envp);
		error_exec("No such file or directory", 127, data);
	}
	path = ft_split(find_in_env(env, "PATH")->content, ':');
	while (path[nb_tab_path] != NULL && ft_strlen(command->options[0]) > 0)
	{
		full_path = ft_strjoin3(path[nb_tab_path], "/", command->options[0]);
		exec_command(full_path, envp, data, full_path);
		nb_tab_path++;
		free(full_path);
	}
	ft_free_tab(path);
	ft_free_tab(envp);
	error_exec("command not found", 127, data);
}
