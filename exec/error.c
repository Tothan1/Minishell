/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:28:07 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/07 11:31:28 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	msg_error(char *command, char *error)
{
	char	*msg_global;
	char	*msg_command;

	msg_command = ft_strjoin(command, ": ");
	if (command != NULL)
		msg_global = ft_strjoin3("Minishell: ", msg_command, error);
	else
		msg_global = ft_strjoin("Minishell ", error);
	ft_putstr_fd(msg_global, 2);
	ft_putstr_fd("\n", 2);
	free(msg_global);
	free(msg_command);
}

void	error_command(char *command, char *error, int nb_exit)
{
	msg_error(command, error);
	exit(nb_exit);
}

void	error_exec(char *msg, int status, t_data *data)
{
	msg_error(data->current->options[0], msg);
	ft_close(data->exec->input, data->exec->output);
	if (data->exec->nb_command != data->exec->pipefd[3])
		close(data->exec->pipefd[0]);
	free_all(data, "to free");
	exit(status);
}
