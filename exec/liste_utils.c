/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   liste_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 20:13:46 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/03 18:03:29 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

t_env	*lstnew(char *title, char * content, int index)
{
	t_env	*newlst;

	newlst = malloc(sizeof(t_env));
	if (!newlst)
		return (NULL);
	newlst->Title = title;
	newlst->content = content;
	newlst->next = NULL;
	newlst->index = index;
	newlst->previous = NULL;
	return (newlst);
}

void	lstadd_front(t_env **lst, t_env *new, t_env *previous)
{
	t_env	*tail;

	(void)previous;
	if (!*lst)
	{
		*lst = new;
		new->previous = new;
		new->next = new;
	}
	else
	{
		tail = (*lst)->previous;
		new->next = *lst;
		new->previous = tail;
		tail->next = new;
		(*lst)->previous = new;
		*lst = new;
	}
}

void	lstadd_back(t_env **lst, t_env *new)
{
	if (*lst == NULL)
	{
		*lst = new;
		new->previous = new;
		new->next = new;
	}
	else
	{
		new->previous = (*lst)->previous;
		new->next = *lst;
		((*lst)->previous)->next = new;
		(*lst)->previous = new;
	}
}

int	lstsize2(t_command *lst)
{
	int		i;
	t_command	*verif;

	verif = lst;
	i = 0;
	if (!lst)
		return (0);
	while (lst != verif || i == 0)
	{
		lst = lst->next;
		i++;
	}
	return (i);
}


int	lstsize(t_env *lst)
{
	int		i;
	t_env	*verif;

	verif = lst;
	i = 0;
	if (!lst)
		return (0);
	while (lst != verif || i == 0)
	{
		lst = lst->next;
		i++;
	}
	return (i);
}

t_env	*lstlast(t_env *lst)
{
	int	i;

	i = 0;
	if (lst == NULL)
		return (NULL);
	while (i < lstsize(lst))
	{
		lst = lst->next;
		i++;
	}
	lst = lst->previous;
	return (lst);
}
