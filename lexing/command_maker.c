/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_maker.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 14:50:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/07 18:29:40 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "lexxing.h"

static t_input *ft_new_t_input()
{
	t_input *cmd;

	cmd = malloc(sizeof(t_input));
	if (!cmd)
		return (NULL);
	cmd->command = NULL;
	cmd->options = NULL;
	cmd->next = NULL;
	cmd->prev = NULL;
	cmd->input = NULL;
	cmd->output = NULL;
}

static int	ft_first_cmd(t_input *cmd, t_token *curr)
{
	int	ac;

	ac = 0;
	cmd->command = ft_strdup(curr->value);
	while (ft_is_type_redir(curr))
	{
		cmd->options[ac] = ft_strdup(curr->value);
		ac++;
		curr = curr->next;
	}
	cmd->options[ac] = NULL;
}

int	ft_put_in_command(t_token *first)
{
	t_token *curr;
	t_input	*cmd;
	int		i;
	int		ac;

	curr = first;
	cmd = ft_new_t_input();
	i = 0;
	while (curr)
	{
		if (curr->type == WORD && i == 0)
			cmd = ft_first_cmd(cmd, curr);
		if (curr->type)
		curr = curr->next;
	}
	return (0);
}