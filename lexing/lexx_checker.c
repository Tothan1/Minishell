/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexx_checker.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 14:12:35 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/20 16:29:08 by lverschu         ###   ########.fr       */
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

	curr = first;
	while (curr)
	{
		next = curr->next;
		if (ft_is_type_redir(curr) && (!next || ft_is_type_redir(next)))
		{
			if (!next)
				c = "newline";
			else
				c = next->value;
			ft_putstr_fd("bash: syntax error near unexpected token `", 2);
			ft_putstr_fd(c, 2);
			ft_putchar_fd((char)39, 2);
			ft_putchar_fd('\n', 2);
			return (1);
		}
		curr = next;
	}
	return (0);
}
