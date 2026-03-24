/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing_main_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 16:20:22 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/24 17:07:37 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexxing.h"

int	ft_is_separator(char *c)
{
	if (c == '|' || c == '\t' || c == '>' || c == '<' || c == ' ')
		return (1);
	else
		return (0);
}

int	is_space_or_tab(char *c)
{
	if (c == '\t' || c == ' ')
		return (1);
	else
		return (0);
}
