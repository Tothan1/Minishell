/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:28:07 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/10 17:04:33 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	error_command(char *command, char *error, int nb_exit)
{
	msg_error(command, error);
	exit(nb_exit);
}

void	error_exec(t_input *command, char *msg_error, int status)
{
	ft_free_t_input(command);
	error_command(command->options[0], msg_error, status);
}

void	msg_error(char *command, char *error)
{
	char *msg_global;
	char *msg_command;

	msg_command = ft_strjoin(command, ": ");
	if (command != NULL)
		msg_global = ft_strjoin3("bash: ", msg_command, error);
	else
		msg_global = ft_strjoin("bash ", error);
	ft_putstr_fd(msg_global, 2);
	ft_putstr_fd("\n", 2);
	free(msg_global);
	free(msg_command);
}