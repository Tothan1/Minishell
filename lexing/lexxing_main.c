/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing_main.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 17:56:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/24 17:25:00 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "lexxing.h"

t_token	*ft_put_token(char *line)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token);
		return (NULL);
	
}

//tell where is next token by incrementing while it s space or tab
int	ft_next_token(char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (0);
	while (line[i] && is_space_or_tab(line[i]))
		i++;
	return (i);
}

//fonction controle principale du lexxing
// < > << >> |
int	main_lexxing(char *line)
{
	t_token	*first;
	t_token	*tmp;
	int		i;

	i = 0;
	first = malloc(sizeof(t_token));
	tmp = first;
	while (line[i])
	{
		i += ft_next_token(&line[i]);
		tmp = ft_put_token(&line[i]);
		if (!tmp)
			return (1); //free tous les tokens ici en cas d erreur malloc
		tmp = tmp->next;
	}
}
