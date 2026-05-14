/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in_commands.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 16:55:18 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/14 22:22:33 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	update_pwd_oldpwd_in_env(t_data *data)
{
	char	new_cwd[PATH_MAX];
	char	**split;
	char	*join;

	if (find_in_env(data->env, "OLDPWD") != NULL)
	{
		free(find_in_env(data->env, "OLDPWD")->content);
		find_in_env(data->env, "OLDPWD")->content = ft_strdup(data->pwd);
	}
	getcwd(new_cwd, sizeof(new_cwd));
	if (find_in_env(data->env, "PWD") != NULL)
	{
		free(find_in_env(data->env, "PWD")->content);
		find_in_env(data->env, "PWD")->content = ft_strdup(new_cwd);
	}
	else
	{
		join = ft_strjoin("PWD=", new_cwd);
		if (!join)
			return ;
		split = ft_split(join, '\0');
		free(join);
		build_or_add_env(split, &data->env, data);
		ft_free_tab(split);
	}
}

void	command_cd2(t_data *data, char *join, char *path, int error)
{
	struct stat	st;

	if (path[0] == '-')
	{
		if (find_in_env(data->env, "OLDPWD") == NULL)
			error = msg_error("cd", "OLDPWD not set");
		else
			chdir(find_in_env(data->env, "OLDPWD")->content);
	}
	else if (data->current->options[2] == NULL && path != NULL
		&& chdir(path) != 0)
	{
		if (stat(path, &st) == 0 && S_ISDIR(st.st_mode) == 0)
			error = msg_error(join, "Not a directory");
		else
			error = msg_error(join, "No such file or directory");
	}
	else if (!data->pwd)
		error = msg_error(NULL, ": current directory does not exist");
	else if (data->current->options[2])
		error = msg_error("cd", "too many arguments");
	else
		update_pwd_oldpwd_in_env(data);
	if (error == 1)
		data->error_status = 1;
}

void	command_cd(char *path, t_data *data)
{
	char	*join;
	int		error;

	error = 0;
	join = ft_strjoin("cd: ", path);
	if (!join)
		return ;
	if (path == NULL)
	{
		if (find_in_env(data->env, "HOME") != NULL)
		{
			path = find_in_env(data->env, "HOME")->content;
			if (chdir(path) == -1)
				error = msg_error(join, "No such file or directory");
			else
				update_pwd_oldpwd_in_env(data);
		}
		else
			error = msg_error("cd", "HOME not set");
	}
	else
		command_cd2(data, join, path, error);
	if (error == 1)
		data->error_status = 1;
	free(join);
}

int	is_correct_digit(char **options)
{
	int	i;

	i = 0;
	ft_atoll(options[1]);
	if (options[1][i] != '\0' && (options[1][i] == '-' || options[1][i] == '+'))
		i++;
	while (options[1][i] != '\0' && ft_isdigit(options[1][i]) == 1)
		i++;
	if (options[1][i] == '\0' && options[1][i - 1] != '-' && options[1][i
		- 1] != '+' && errno != ERANGE)
		return (1);
	else
		return (0);
}

void	parsing_exit(t_input *input, t_data *data)
{
	int	nb_options;
	int	all_digit;

	nb_options = 0;
	while (input->options[nb_options + 1] != NULL)
		nb_options++;
	all_digit = 0;
	if (nb_options > 0)
		all_digit = is_correct_digit(input->options);
	if (nb_options == 0)
		ft_exit(data->old_error_status, data->line, data, NULL);
	else if (nb_options == 1 && all_digit == 1)
		ft_exit(ft_atoll(input->options[1]), data->line, data, NULL);
	else if (nb_options >= 1 && all_digit == 0)
		ft_exit(2, data->line, data, input->options[1]);
	else
	{
		write(1, "exit\n", 5);
		msg_error("exit", "too many arguments");
		data->error_status = 1;
	}
}
