/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_what_is.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 16:20:22 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/02 15:45:23 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	ft_is_quotes(char c)
{
	if (!c)
		return (0);
	if (ft_is_d_quotes(c) || ft_is_s_quotes(c))
		return (1);
	return (0);
}

int	ft_is_redirect(char c)
{
	if (!c)
		return (0);
	if (c == '|' || c == '>' || c == '<')
		return (1);
	return (0);
}

int	ft_is_d_quotes(char c)
{
	if (!c)
		return (0);
	if ((int)c == 34)
		return (1);
	return (0);
}

int	ft_is_s_quotes(char c)
{
	if (!c)
		return (0);
	if ((int)c == 39)
		return (1);
	return (0);
}

int	ft_is_space_or_tab(char c)
{
	if (!c)
		return (0);
	if (c == '\t' || c == ' ')
		return (1);
	return (0);
}
