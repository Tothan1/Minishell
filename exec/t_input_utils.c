/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   t_input_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 12:53:28 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/11 18:50:44 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"


int	lstsize_for_t_input(t_input *lst)
{
	int count;

	count = 0;
	if (!lst)
		return (count);
	while (lst->prev != NULL)
		lst = lst->prev;
	while (lst != NULL)
	{
			count++;
		lst = lst->next;
	}
	return (count);
}
t_input	*lstlast2(t_input *lst)
{
	if (lst == NULL)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

void	lstadd_back_for_t_input(t_input **lst, t_input *new)
{
	t_input	*last;

	if (*lst == NULL)
		*lst = new;
	else
	{
		last = lstlast2(*lst);
		last->next = new;
		new->prev = last;
	}
}
