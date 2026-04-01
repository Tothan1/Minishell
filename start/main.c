/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:04:03 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/01 19:04:32 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"


int	main(int ac, char **av, char **envp)
{
	t_utils	utils;
	t_env	*env;
	char *test[1];
	(void)ac;
	(void)av;
	env = NULL;
	build_or_add_env(envp, &env);
	test[0] = "test=ty";
	build_or_add_env(test, &env);
	print_env(env);
	printf("\n\n\n\n\n\n\n\n\n");
	remove_env(&env, "test");
	print_env(env);
	while(1)
	{
		utils.line = readline("\x1b[32mMinishell>\x1b[0m");
		if (!utils.line)
			ft_exit(1, utils.line);
	//	if (!main_lexxing(line))
	//		return(0); //faire un truc ici
		add_history(utils.line);
		free(utils.line);
		// ft_free_struct (free la structure t_input)
		printf("sfsf\n");
		// if(utils.new_line == 1)
			// rl_on_new_line();
	}

	return (1);
}
