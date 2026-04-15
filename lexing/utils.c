/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 17:08:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/09 19:32:11 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

//finds len until next space/tab/redirect
int	ft_len_finder(char *line)
{
	int	i;

	if (!line)
		return (0);
	i = 0;
	while (line[i] && !ft_is_space_or_tab(line[i]) && !ft_is_redirect(line[i]) && !ft_is_quotes(line[i]))
		i++;
	return (i);
}
