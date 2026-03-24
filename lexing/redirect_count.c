/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_count.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 19:39:15 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/24 12:23:06 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "lexxing.h"

// 1 = < , 2 = > , 3 = << , 4 = >> , 5 = |
static int	ft_which_redirect(char *place)
{
	int	i;

	i = 0;
	if (place[i] == '|')
		return (5);
	else if (place[i] == '<')
	{
		if (place[i + 1] == place[i])
			return (1);
		else
			return (3);
	}
	else if (place[i] == '>')
	{
		if (place[i + 1] == place[i])
			return (2);
		else
			return (4);
	}
	else
		return (0);
}

//place each redirect as an int between 1-5 in a int*, 6 in tab[0] if no redirect
static int	*ft_alloc_tab(char *line, int *tab)
{
	int	i;
	int	count;

	count = 0;
	i = 0;
	while (line[i])
	{
		if (ft_which_redirect(&line[i]))
		{
			tab[count] = ft_which_redirect(&line[i]);
			count++;
		}
		i++;
	}
	tab[count] = 0;
	if (count == 0)
		tab[count] = 6;
	return (tab);
}

int	*redirect_count_main(char *line)
{
	int	i;
	int	count;
	int	*tab;

	tab = NULL;
	count = 0;
	i = 0;
	while (line[i])
	{
		if (line[i] == '|')
			count++;
		else if (line[i] == '<' || line[i] == '>')
		{
			if (line[i + 1] == line[i])
				count++;
			else
				count++;
		}
		i++;
	}
	tab = malloc(sizeof(int) * count + 1);
	if (!tab)
		return (NULL);
	return (ft_alloc_tab(line, tab));
}
