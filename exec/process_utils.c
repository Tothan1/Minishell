/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 14:47:08 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/11 17:46:18 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

//TODO cas ou : << EOF, pas de commande

int	command_parent(t_data *data)
{
	if (!data->current->options)
		return (0);
	if (((ft_strncmp(data->current->options[0], "cd", 2)) == 0)
		|| ((ft_strncmp(data->current->options[0], "export", 6)) == 0)
		|| (ft_strncmp(data->current->options[0], "unset", 5)) == 0
		|| (ft_strncmp(data->current->options[0], "exit", 4)) == 0)
		return (1);
	else
		return (0);
}

void	ft_close(t_data *data, int input, int output)
{
	if(data->exec->command_parent_in_here_doc && data->exec->command_parent_in_here_doc == 0)
		free_all(data, "to_free");
	if (input != -1)
	{
		if (input != 0)
			close(input);
		if (input != 0)
			close(0);
	}
	if (output != -1)
	{
		if (output != 1)
			close(output);
		if (output != 1)
			close(1);
	}
}
