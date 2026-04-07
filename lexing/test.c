/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 17:02:00 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/03 16:09:26 by lverschu         ###   ########.fr       */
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
	t_token *temp;

	temp = first;
	while (first)
	{
		printf("%s ___ %d\n", first->value, first->type);
		first = first->next;
	}
	ft_token_list_cleaner(temp);
	return (0);
}