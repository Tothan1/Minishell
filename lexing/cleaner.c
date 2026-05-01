/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleaner.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 13:28:03 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/22 17:32:59 by tle-rhun         ###   ########.fr       */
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
	int		i;
	t_input	*tmp;

	if (!cmd)
		return ;
	while (cmd)
	{
		tmp = cmd;
		cmd = cmd->next;
		i = 0;
		while (tmp->options && tmp->options[i])
		{
			free(tmp->options[i]);
			i++;
		}
		if (tmp->options)
			free(tmp->options);
		tmp->prev = NULL;
		tmp->next = NULL;
		if (tmp->input)
			free(tmp->input);
		if (tmp->output)
			free(tmp->output);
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
