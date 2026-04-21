/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexx_checker.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 14:12:35 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/21 17:16:59 by lverschu         ###   ########.fr       */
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
			ft_putstr_fd("bash: syntax error near unexpected token `", 2);
			if (!next)
				c = "newline";
			else
				c = curr->value;
			ft_putstr_fd(c, 2);
			return (ft_putstr_fd("\'\n", 2), 1);
		}
		if (curr->type == PIPE && i == 0)
			return (ft_putstr_fd("bash: syntax error near unexpected token `|\'\n", 2), 1);
		curr = next;
		i++;
	}
	return (0);
}
