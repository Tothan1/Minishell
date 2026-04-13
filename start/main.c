/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 17:33:16 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/13 15:09:10 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

// FINIR CE MAIN
int	main(int ac, char **av, char **envp)
{
	t_env	*env;
	t_data	data;
	char	*line;

	(void)ac;
	(void)av;
	env = NULL;
	build_or_add_env(envp, &env);
	data.env = env;
	data.first = NULL;
	data.current = NULL;
	while (1)
	{
		line = readline("Minishell>");
		if (line == NULL || ft_strncmp(line, "exit", 4) == 0)
			ft_exit(1, line, env);
		add_history(line);
		main_lexxing(line, &data);
		ft_free_t_input(data.first);
		env = data.env;
		free(line);
	}
	return (0);
}
