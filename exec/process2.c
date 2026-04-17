/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 14:47:35 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/17 18:13:37 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	redirection_in_child_process(t_data *data)
{
	if (ft_strncmp(data->current->options[0], "echo",
			ft_strlen(data->current->options[0])) == 0)
		command_echo(data->current, &data->current->options[1], data);
	else if (ft_strncmp(data->current->options[0], "env",
			ft_strlen(data->current->options[0])) == 0)
		print_env(data->env);
	else if (ft_strncmp(data->current->options[0], "pwd",
			ft_strlen(data->current->options[0])) == 0)
		command_pwd();
	else
		command_in_env(data->current, data->env);
	if (data->new_line == 1)
		printf("\n");
	data->new_line = 1;
}

void	redirection(t_data *data)
{
	if (ft_strncmp(data->current->options[0], "cd",
			ft_strlen(data->current->options[0])) == 0)
		command_cd(data->current->options[1], data);
	else if (ft_strncmp(data->current->options[0], "export",
			ft_strlen(data->current->options[0])) == 0)
	{
		build_or_add_env(&data->current->options[1], &data->env);
		// printf("\n\n\n\nexport arg:%s\n\n\n\n", data->current->options[2]);
	}
	else if (ft_strncmp(data->current->options[0], "unset",
			ft_strlen(data->current->options[0])) == 0)
		remove_env(&data->env, &data->current->options[1]);
}