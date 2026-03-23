/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing_main.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 17:56:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/23 19:39:23 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"



//fonction controle principale du lexxing
int	main_lexxing(char *line)
{
	int	*count_redirect;

	if (!line)
		return (1);
	count_redirect = ft_count_redirect(line); //compte les redirects <<, >>, <, >, |
	
}