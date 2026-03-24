/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing_main.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 17:56:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/24 13:23:42 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "lexxing.h"


//fonction controle principale du lexxing
int	main_lexxing(char *line)
{
	t_lex_data	*valise;

	if (!line)
		return (1);
	valise = malloc(sizeof(t_lex_data));
	if (!valise)
		return (1);
	valise->redirect = redirect_count_main(line); //compte les redirects <<, >>, <, >, |
	
}