/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 17:02:00 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/30 18:05:19 by lverschu         ###   ########.fr       */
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

void	print_test(t_token *first)
{
	while (first)
	{
		printf("%s ___ %d\n", first->value, first->type);
		first = first->next;
	}
}