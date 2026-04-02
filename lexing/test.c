/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 17:02:00 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/02 20:15:51 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "lexxing.h"

int main(void)
{
	char	*line;

	line = readline(">");
	main_lexxing(line);
	free(line);
	return (0);
}

int	print_test(t_token *first)
{
	t_token *supp;
	t_token	*prev;

	prev = NULL;
	supp = first;
	while (first)
	{
		printf("%s ___ %d\n", first->value, first->type);
		first = first->next;
	}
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