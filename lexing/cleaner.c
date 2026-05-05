/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleaner.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 13:28:03 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/05 15:19:53 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
typedef struct s_input
{
	char			**options;
	char			*input;
	t_redir			type_input;
	char			*output;
	t_redir			type_output;
	struct s_input	*next;
e	struct s_input	*prev;
	t_redir			type;
}					t_input;
*/

void	ft_free_t_input(t_input *cmd)
{
	t_input	*tmp;

	while (cmd)
	{
		tmp = cmd;
		cmd = cmd->next;
		if (tmp->options)
		{
			ft_free_tab(tmp->options);
			tmp->options = NULL;
		}
		if (tmp->delimiter)
		{
			ft_free_tab(tmp->delimiter);
			tmp->delimiter = NULL;
		}
		tmp->prev = NULL;
		tmp->next = NULL;
		if (tmp->input)
		{
			free(tmp->input);
			tmp->input = NULL;
		}
		if (tmp->output)
		{
			free(tmp->output);
			tmp->output = NULL;
		}
		free(tmp);
	}
}

int	ft_token_list_cleaner(t_token *first)
{
	t_token	*supp;
	t_token	*prev;

	prev = NULL;
	supp = first;
	while (supp)
	{
		prev = supp;
		supp = supp->next;
		prev->type = 0;
		prev->next = NULL;
		free(prev->value);
		free(prev);
	}
	return (0);
}

void	*ft_free_one_token(t_token *token)
{
	free(token->value);
	free(token);
	return (NULL);
}
