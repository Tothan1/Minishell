/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_skip.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 21:16:40 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/20 14:40:02 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

//read tha name bru
int	ft_skip_to_next_quote(char *line)
{
	char	quote;
	int		i;

	i = 1;
	quote = line[0];
	while (line[i])
	{
		if (line[i] == quote)
			return (i);
		i++;
	}
	return (0);
}

//read the name aah fct
//skip de 1 ou 2 selon le besoin
int	ft_skip_redirect(char *line)
{
	if (line[0] == '|')
		return (1);
	else if (line[0] == '<')
	{
		if (line[1] == '<')
			return (2);
		return (1);
	}
	else if (line[0] == '>')
	{
		if (line[1] == '>')
			return (2);
		return (1);
	}
	return (0);
}

//fais la meme que len_finder btw mais bon ...
int	ft_skip_word(char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (0);
	while (line[i] && !ft_is_space_or_tab(line[i])
		&& !ft_is_redirect(line[i]) && !ft_is_quotes(line[i]))
		i++;
	return (i);
}

//tell where is next token by incrementing while it s space or tab
int	ft_skip_space(char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (0);
	while (line[i] && ft_is_space_or_tab(line[i]))
		i++;
	return (i);
}
