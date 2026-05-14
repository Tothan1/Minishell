/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in_commands2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 20:57:29 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/14 20:58:10 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	command_echo(t_input *input, char **print, t_data *data)
{
	int	j;
	int	i;

	j = 0;
	(void)input;
	while (print[j])
	{
		i = 1;
		if (print[j][0] != '-')
			break ;
		while (print[j][i] == 'n')
			i++;
		if (!print[j][i] && print[j][i - 1] == 'n')
			data->new_line = 0;
		else
			break ;
		j++;
	}
	while (print[j] != NULL)
	{
		ft_putstr_fd(print[j], 1);
		j++;
		if (print[j])
			ft_putchar_fd(' ', 1);
	}
}
