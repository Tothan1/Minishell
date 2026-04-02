/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing_main.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 17:56:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/02 21:19:17 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "lexxing.h"

t_token	*ft_make_token_list(int i, t_token *first, t_token *prev, char *line)
{
	t_token	*next;

	while (line[i])
	{
		i += ft_skip_space(&line[i]);
		if (!line[i])
			break ;
		if (ft_is_redirect(line[i]) == 1)
			next = ft_put_redirect(&line[i], &i);
		else if (ft_is_quotes(line[i]) == 1)
			next = ft_put_quotes(&line[i], &i);
		else
			next = ft_put_token(&line[i], &i);
		if (!next)
			return (printf("\n next empty\n"),NULL);
		if (!first)
			first = next;
		if (prev)
			prev->next = next;
		prev = next;
	}
	return (first);
}

//fonction controle principale du lexxing
// < > << >> |
//free tous les tokens ici en cas d erreur malloc a la ligne if (!tmp) 
//gere toute les erreurs en vrai
int	main_lexxing(char *line)
{
	t_token	*first;
	t_token	*prev;
	int		i;

	i = 0;
	first = NULL;
	prev = NULL;
	first = ft_make_token_list(i, first, prev, line);
	return (print_test(first));
}
