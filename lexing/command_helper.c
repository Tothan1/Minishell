/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_helper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/20 15:27:52 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/12 22:06:50 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

t_input	*cmdhlp_pipe(t_input *cmd)
{
	cmd->next = ft_new_t_input();
	if (!cmd->next)
		return (NULL);
	cmd->next->prev = cmd;
	return (cmd->next);
}

int	ft_fd_creat(char *output)
{
	int	fd;

	fd = open(output, O_CREAT, 0644);
	if (fd == -1)
		return (-1);
	close(fd);
	return (0);
}

char	**ez_init(char *value)
{
	char	**res;

	res = malloc(sizeof(char *) * 2);
	if (!res)
		return (NULL);
	res[0] = ft_strdup(value);
	res[1] = NULL;
	return (res);
}

void	ft_free_if_io(t_input *cmd, t_redir i)
{
	if (i == REDIR_OUT || i == APPEND)
	{
		if (cmd->output)
			free(cmd->output);
	}
	else if (i == REDIR_IN)
	{
		if (cmd->input)
			free(cmd->input);
	}
}
