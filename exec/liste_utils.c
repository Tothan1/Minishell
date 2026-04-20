/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   liste_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 20:13:46 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/20 16:07:20 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

t_env	*lstnew(char *title, char *content, int index)
{
	t_env	*newlst;

	newlst = malloc(sizeof(t_env));
	if (!newlst)
		return (NULL);
	newlst->title = title;
	newlst->content = content;
	newlst->index = index;
	newlst->next = NULL;
	newlst->previous = NULL;
	return (newlst);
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

void	lstadd_back(t_env **lst, t_env *new)
{
	t_env	*last;

	if (*lst == NULL)
		*lst = new;
	else
	{
		last = lstlast(*lst);
		last->next = new;
		new->previous = last;
	}
}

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

int	lstsize(t_env *lst)
{
	int	i;

	i = 0;
	while (lst->previous != NULL)
		lst = lst->previous;
	while (lst != NULL)
	{
		i++;
		lst = lst->next;
	}
	return (i);
}

t_env	*lstlast(t_env *lst)
{
	if (lst == NULL)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

/* t_env	*lstfirst(t_env *lst)
{
	if (lst == NULL)
		return (NULL);
	while (lst->previous != NULL)
		lst = lst->previous;
	return (lst);
} */
