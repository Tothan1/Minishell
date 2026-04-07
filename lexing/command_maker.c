/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_maker.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 14:50:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/07 20:46:29 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "lexxing.h"
 
//plein de trucs a reparer ici, boucle infini qq part + ca marche juste pas

static t_input *ft_new_t_input()
{
	t_input *cmd;

	cmd = malloc(sizeof(t_input));
	if (!cmd)
		return (NULL);
	cmd->options = NULL;
	cmd->next = NULL;
	cmd->prev = NULL;
	cmd->input = NULL;
	cmd->output = NULL;
	return (cmd);
}

static int	ft_next_redir_word(t_token *curr)
{
	int	i;

	i = 1;
	if (!curr)
		return (0);
	while (curr->next)
	{
		curr = curr->next;
		if (curr->type == REDIR_IN || curr->type == REDIR_OUT || curr->type == PIPE)
			return (i);
		i++;
	}
	return (0);
}

static t_input	*ft_first_cmd(t_input *cmd, t_token *curr)
{
	int	ac;

	ac = 0;
	cmd->options = malloc(sizeof(char *) * (ft_next_redir_word(curr) + 1));
	if (!cmd->options)
		return(NULL);
	cmd->options[0] = ft_strdup(curr->value);
	if (!cmd->options[0])
		return (NULL);
	while (ft_is_type_redir(curr))
	{
		cmd->options[ac] = ft_strdup(curr->value);
		if (!cmd->options[ac])
			return (NULL); //+free ici
		ac++;
		curr = curr->next;
	}
	cmd->options[ac] = NULL;
	return (cmd);
}

t_input	*ft_put_in_command(t_token *first)
{
	t_token *curr;
	t_input	*cmd;
	t_input	*first_command;
	int		i;

	curr = first;
	cmd = ft_new_t_input();
	first_command = cmd;
	i = 0;
	while (curr)
	{
		if (curr->type == WORD && i == 0)
			return (cmd = ft_first_cmd(cmd, curr));
		if (curr->type)
		curr = curr->next;
	}
	return (first_command);
}
