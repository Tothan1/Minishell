/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   t_input_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 12:53:28 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/27 13:49:29 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	lstsize_for_t_input(t_input *lst)
{
	int	i;

	i = 0;
	if (!lst)
		return (i);
	while (lst->prev != NULL)
		lst = lst->prev;
	while (lst != NULL)
	{
		i++;
		lst = lst->next;
	}
	return (i);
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
