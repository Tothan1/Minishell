/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:28:07 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/14 22:59:14 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	error_input_or_output(t_data *data, int input, int output)
{
	char	*msg_error;

	msg_error = NULL;
	if (input == -1)
		msg_error = ft_strjoin("Minishell: ", data->current->input);
	else if (output == -1)
		msg_error = ft_strjoin("Minishell: ", data->current->output);
	if (!msg_error)
		return ;
	perror(msg_error);
	free(msg_error);
	ft_close(data, input, output);
	exit(EXIT_FAILURE);
}

char	**env_empty(void)
{
	char	**envp;
	char	cwd[PATH_MAX];

	getcwd(cwd, sizeof(cwd));
	envp = (char **)malloc(sizeof(char *) * (4));
	if (!envp)
		return (NULL);
	envp[0] = ft_strjoin("PWD=", cwd);
	if (!envp[0])
		return (NULL);
	envp[1] = "SHLVL=1";
	envp[2] = ft_strjoin3("_=", cwd, "/./minishell");
	if (!envp[2])
	{
		free(envp[0]);
		return (NULL);
	}
	envp[3] = NULL;
	return (envp);
}

int	msg_error(char *command, char *error)
{
	char	*msg_global;
	char	*msg_command;

	msg_command = ft_strjoin(command, ": ");
	if (!msg_command)
		return (1);
	if (command != NULL)
	{
		msg_global = ft_strjoin3("Minishell: ", msg_command, error);
		if (!msg_global)
			return (1);
	}
	else
	{
		msg_global = ft_strjoin("Minishell: ", error);
		if (!msg_global)
			return (1);
	}
	ft_putstr_fd(msg_global, 2);
	ft_putstr_fd("\n", 2);
	free(msg_global);
	free(msg_command);
	return (1);
}

void	error_command(char *command, char *error, int nb_exit)
{
	msg_error(command, error);
	exit(nb_exit);
}

void	error_exec(char *msg, int status, t_data *data)
{
	msg_error(data->current->options[0], msg);
	ft_close(data, data->exec->input, data->exec->output);
	exit(status);
}
