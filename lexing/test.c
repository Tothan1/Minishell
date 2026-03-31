/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 17:02:00 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/31 21:42:58 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "lexxing.h"

int main(int ac, char **av)
{
	(void)ac;
	main_lexxing(av[1]);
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