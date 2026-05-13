/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_maker.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 14:50:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/13 15:24:37 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	**ft_add_strstr(t_token *token, char **delimiter)
{
	char	**res;
	int		i;

	i = 0;
	res = NULL;
	if (!delimiter)
		return (ez_init(token->value));
	while (delimiter[i])
		i++;
	res = malloc(sizeof(char *) * (i + 2));
	if (!res)
		return (NULL);
	i = 0;
	while (delimiter[i])
	{
		res[i] = delimiter[i];
		i++;
	}
	res[i] = ft_strdup(token->value);
	res[i + 1] = NULL;
	free(delimiter);
	return (res);
}

static t_input	*ft_cmd_add_redir(t_token *token, t_input *cmd, t_redir i)
{
	ft_free_if_io(cmd, i);
	if (i == APPEND || i == REDIR_OUT)
	{
		cmd->output = ft_strdup(token->value);
		if (!cmd->output)
			return (NULL);
		cmd->type_output = i;
		if (ft_fd_creat(cmd->output) == -1)
			msg_error("open", "Failed to create file");
	}
	else if (i == REDIR_IN)
	{
		cmd->input = ft_strdup(token->value);
		if (!cmd->input)
			return (NULL);
		cmd->type_input = i;
	}
	else if (i == HEREDOC)
	{
		cmd->delimiter = ft_add_strstr(token, cmd->delimiter);
		if (!cmd->delimiter)
			return (NULL);
		cmd->type_input = i;
	}
	return (cmd);
}

static t_input	*ft_cmd_add_option(t_token *curr, t_input *cmd)
{
	int		i;
	int		j;
	char	**new;

	i = 0;
	while (cmd->options && cmd->options[i])
		i++;
	new = malloc(sizeof(char *) * (i + 2));
	if (!new)
		return (NULL);
	j = 0;
	while (j < i)
	{
		new[j] = cmd->options[j];
		j++;
	}
	new[i] = ft_strdup(curr->value);
	if (!new[i])
		return (NULL);
	new[i + 1] = NULL;
	free(cmd->options);
	cmd->options = new;
	return (cmd);
}

t_input	*ft_put_in_command(t_token *first)
{
	t_token	*curr;
	t_input	*cmd;
	t_input	*first_command;
	t_redir	i;

	curr = first;
	cmd = ft_new_t_input();
	first_command = cmd;
	while (curr)
	{
		if (curr->type == WORD)
			cmd = ft_cmd_add_option(curr, cmd);
		else if (ft_is_type_io(curr->type))
		{
			i = curr->type;
			curr = curr->next;
			cmd = ft_cmd_add_redir(curr, cmd, i);
		}
		else if (curr->type == PIPE)
			cmd = cmdhlp_pipe(cmd);
		if (!cmd)
			return (ft_free_t_input(first_command), NULL);
		curr = curr->next;
	}
	return (first_command);
}
