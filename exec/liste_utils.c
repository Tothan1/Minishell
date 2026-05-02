/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   liste_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 20:13:46 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/27 12:54:32 by lverschu         ###   ########.fr       */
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
