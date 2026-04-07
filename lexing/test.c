/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 17:02:00 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/07 20:41:44 by lverschu         ###   ########.fr       */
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
/*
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
	(void *)first;
	return (0);
}
*/
int	print_test2(t_input *first)
{
	int i;

	while (first)
	{
		i = 0;
		while (first->options[i])
		{
			printf("%s\n", first->options[i]);
			i++;
		}
		first = first->next;
	}
	return (0);
}