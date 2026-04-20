/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexx_checker.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 14:12:35 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/20 16:00:16 by lverschu         ###   ########.fr       */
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

	curr = first;
	while (curr)
	{
		next = curr->next;
		if (ft_is_type_redir(curr) && ft_is_type_redir(next))
		{
			printf("bash: syntax error near unexpected token `%s%c\n",
				curr->value, 39);
			return (1);
		}
		curr = next;
	}
	return (0);
}
