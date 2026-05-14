/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexx_checker.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 14:12:35 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/14 19:11:29 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

//verif si c est ni un word ni des quotes (single et double)
int	ft_is_type_redir(t_token *first)
{
	if (!first)
		return (0);
	if (first->type != WORD && first->type != S_QUOTE && first->type != D_QUOTE)
		return (1);
	return (0);
}

static void	ft_put_error(char *token)
{
	ft_putstr_fd("Minishell: syntax error near unexpected token `", 2);
	ft_putstr_fd(token, 2);
	ft_putstr_fd("\'\n", 2);
}

//ici verifier si d autres cas(aziii chiiil)
int	ft_lexx_checker(t_token *first)
{
	t_token	*next;
	t_token	*curr;
	char	*c;
	int		i;

	i = 0;
	curr = first;
	while (curr)
	{
		next = curr->next;
		if (ft_is_type_redir(curr) && (!next || ft_is_type_redir(next)))
		{
			if (!next)
				c = "newline";
			else
				c = curr->value;
			ft_put_error(c);
			return (1);
		}
		if (curr->type == PIPE && i == 0)
			return (ft_put_error("|"), 1);
		curr = next;
		i++;
	}
	return (0);
}

int ft_quote_count(char *line)
{
	int	i;
	int	s_q;
	int	d_q;
	
	i = 0;
	s_q = 0;
	d_q = 0;
	while (line[i])
	{
		if (line[i] == '\'')
			s_q++;
		else if (line[i] == '"')
			d_q++;
		i++;
	}
	if (s_q % 2 != 0 || d_q % 2 != 0)
		return (0);
	return (1);
}

int	ft_quote_check(char *line)
{
	int	i;
	int	active_q;

	i = 0;
	active_q = 0;
	while (line[i])
	{
		if (active_q == 0)
		{
			if (line[i] == 39 || line[i] == 34)
				active_q = line[i];
		}
		else
		{
			if (line[i] == active_q)
				active_q = 0;
		}
		i++;
	}
	if (active_q || !ft_quote_count(line))
		return (0);
	return (1);
}

/*
int	ft_quote_check(char *line)
{
	int		i;
	char	c;

	i = 0;
	while (line[i])
	{
		if (ft_is_quotes(line[i]))
		{
			c = line[i];
			i++;
			while (line[i] && line[i] != c)
				i++;
			if (!line[i])
				return (0);
			i++;
		}
		else
			i++;
	}
	return (1);
}
*/