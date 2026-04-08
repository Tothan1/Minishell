/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_maker.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 14:50:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/08 16:39:08 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
 
//plein de trucs a reparer ici, boucle infini qq part + ca marche juste pas

//typedef struct	s_input {
//	char			**options;
//	char			 *input;
//	char			*output;
//	struct s_input	*next;
//	struct s_input	*prev;
//}	t_input;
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
	return (i);
}

static t_input	*ft_first_cmd(t_input *cmd, t_token *curr, int *i)
{
	int	ac;
	int	size;

	size = (ft_next_redir_word(curr) + 1);
	ac = 0;
	cmd->options = malloc(sizeof(char *) * size);
	if (!cmd->options)
		return(NULL);
	while (curr && ac < size && !ft_is_type_redir(curr))
	{
		cmd->options[ac] = ft_strdup(curr->value);
		if (!cmd->options[ac])
			return (ft_free_t_input(cmd), NULL); //+free ici
		ac++;
		curr = curr->next;
	}
	(*i) += ac;
	cmd->options[ac] = NULL;
	return (cmd);
}

t_token	*ft_get_to_i_token(t_token *curr, int i)
{
	int	j;

	j = 0;
	while (curr && j < i)
	{
		curr = curr->next;
		j++;
	}
	return (curr);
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
			return (ft_first_cmd(cmd, curr, &i));
		//{
		//	cmd->next = ft_new_t_input();
		//	cmd = cmd->next;
		//}
		//curr = ft_get_to_i_token(curr, i);
		//printf("\t i == %d\n", i);
		//else if (ft_is_redirect(curr->type))
		//curr = curr->next;
	}
	return (first_command);
}
