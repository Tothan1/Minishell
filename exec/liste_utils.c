/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   liste_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 20:13:46 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/09 17:54:28 by tle-rhun         ###   ########.fr       */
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

/* void	lstadd_front(t_env **lst, t_env *new, t_env *previous)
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
} */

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

int	lstsize2(t_input *lst)
{
	int		i;
	t_input	*tmp;

	tmp = lst;
	i = 0;
	if (!tmp)
		return (0);
	while (tmp)
	{
		tmp = tmp->next;
		i++;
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
