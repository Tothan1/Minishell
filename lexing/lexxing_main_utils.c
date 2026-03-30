/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing_main_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 16:20:22 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/30 17:00:49 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexxing.h"

int	ft_len_finder(char *line)
{
	int	i;

	if (!line)
		return (0);
	i = 0;
	while (line[i] && !ft_is_space_or_tab(line[i]) && !ft_is_redirect(line[i]))
		i++;
	return (i);
}

int	ft_is_redirect(char c)
{
	if (c == '|' || c == '>' || c == '<')
		return (1);
	else
		return (0);
}

int	ft_is_space_or_tab(char c)
{
	if (c == '\t' || c == ' ')
		return (1);
	else
		return (0);
}
