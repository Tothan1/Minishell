/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:04:03 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/23 12:11:19 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int ac, char **envp)
{
	char				*line;

	(void)ac;
	(void)envp;
	while(1)
	{
		line = readline("\x1b[32mMinishell>\x1b[0m");
		if (!line)
			ft_exit(1, line);
//		ft_do(envp);
		add_history(line);
		free(line);
		rl_on_new_line();
	}
	return (1);
}