/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_maker.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 14:50:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/02 18:30:03 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	ft_fd_creat(char *output)
{
	int	fd;

	fd = open(output, O_CREAT, 0644);
	close(fd);
}

char	**ft_add_strstr(t_token *token, char **delimiter)
{
	char	**res;
	int		i;

	i = 0;
	res = NULL;
	if (!delimiter)
	{
		res = malloc(sizeof(char *) * 2); // 2 car nouveau + NULL
		if (!res)
			return (NULL);
		res[0] = ft_strdup(token->value);
		res[1] = NULL;
		return (res);
	}
	while (delimiter[i])
		i++;
	res = malloc(sizeof(char *) * (i + 2)); // 2 car nouveau + NULL
	if (!res)
		return (NULL);
			i = 0;
	while (delimiter[i])
	{
		res[i] = delimiter[i];
		i++;
	}
	res[i] = ft_strdup(token->value);
	free(delimiter);
	return (res);
}

//plein de trucs a reparer ici, boucle infini qq part + ca marche juste pas
static t_input	*ft_cmd_add_redir(t_token *token, t_input *cmd, t_redir i)
{
	if (i == APPEND || i == REDIR_OUT)
	{
		if (cmd->output)
			free(cmd->output);
		cmd->output = ft_strdup(token->value);
		if (!cmd->output)
			return (NULL);
		cmd->type_output = i;
		ft_fd_creat(cmd->output);
	}
	else if (i == REDIR_IN)
	{
		if (cmd->input)
			free(cmd->input);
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
