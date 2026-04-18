/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 14:47:35 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/18 15:38:30 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	redirection_in_child_process(t_data *data)
{
	if (ft_strncmp(data->current->options[0], "echo", 4) == 0)
		command_echo(data->current, &data->current->options[1], data);
	else if (ft_strncmp(data->current->options[0], "env", 3) == 0)
		print_env(data->env);
	else if (ft_strncmp(data->current->options[0], "pwd", 3) == 0)
		printf("%s", find_in_env(data->env, "PWD")->content);
	else if (command_cd_export_or_unset(data))
		redirection(data);
	else
		command_in_env(data->current, data->env);
	if (!command_cd_export_or_unset(data))
		printf("\n");
	exit(0);
}

void	redirection(t_data *data)
{
	if (ft_strncmp(data->current->options[0], "cd", 2) == 0)
		command_cd(data->current->options[1], data);
	else if (ft_strncmp(data->current->options[0], "export", 6) == 0)
	{
		build_or_add_env(&data->current->options[1], &data->env, data);
		// printf("\n\n\n\nexport arg:%s\n\n\n\n", data->current->options[2]);
	}
	else if (ft_strncmp(data->current->options[0], "unset", 5) == 0)
		remove_env(&data->env, &data->current->options[1]);
}