/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:04:03 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/08 10:47:11 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	initialise_test(t_command *command, t_utils *utils, t_env *env)
{
	command->command = "unset";
	command->options = (char **)malloc(sizeof(char *) * (5));
	command->options[0] = ft_strdup(command->command);
	command->options[1] = ft_strdup("SHELL");
	command->options[2] = ft_strdup("SESSION_MANAGER");
	command->options[3] = ft_strdup("COLORTERM");
	command->options[4] = NULL;
	command->input = NULL;
	command->output = NULL;
	utils->env = env;
	command->utils = utils;
	command->next = command;
	command->prev = command;
}

void	initialise_test2(t_command *command, t_utils *utils, t_env *env)
{
	command->command = "env";
	command->options = (char **)malloc(sizeof(char *) * (3));
	command->options[0] = ft_strdup(command->command);
	command->options[1] = NULL;
	command->input = NULL;
	command->output = "prout";
	utils->env = env;
	command->utils = utils;
	command->next = command;
	command->prev = command;
}

int	main(int ac, char **av, char **envp)
{
	t_utils	utils;
	t_env	*env;
	t_command command;
	int i = 0;
	(void)ac;
	(void)av;
	env = NULL;
	build_or_add_env(envp, &env);
	while(i < 1)
	{
		utils.line = readline("\x1b[32mMinishell>\x1b[0m");
		if (utils.line == NULL || ft_strncmp(utils.line, "exit", 4) == 0 )
			ft_exit(1, utils.line);
		// printf("test\n");
		initialise_test(&command, &utils, env);
		mainv1(&command);
		env = utils.env;  // resynchronise la tête
		ft_free_tab(command.options);
	//	if (!main_lexxing(line))
	//		return(0); //faire un truc ici
		add_history(utils.line);
		free(utils.line);
		// utils.line = NULL;
		// if(utils.new_line == 1)
			rl_on_new_line();
		i++;
	}
	i = 0;
	while(i < 1)
	{
		utils.line = readline("\x1b[32mMinishella>\x1b[0m");
		if (utils.line == NULL || ft_strncmp(utils.line, "exit", 4) == 0 )
			ft_exit(1, utils.line);
		// printf("test\n");
		initialise_test2(&command, &utils, env);
		mainv1(&command);
		env = utils.env;  // resynchronise la tête
		ft_free_tab(command.options);
	//	if (!main_lexxing(line))
	//		return(0); //faire un truc ici
		add_history(utils.line);
		free(utils.line);
		// utils.line = NULL;
		// if(utils.new_line == 1)
			rl_on_new_line();
		i++;
	}

	return (1);
}


/*
	test de fonction de l'env avec BUILD_ADD_OR_ENV ET REMOVE_ENV
int	main(int ac, char **av, char **envp)
{
	t_utils	utils;
	t_env	*env;
	char *test[3];
	char *test2[2];
	(void)ac;
	(void)av;
	env = NULL;
	build_or_add_env(envp, &env);
	test[0] = "test=ty";
	test[1] = "ta=ty";
	test[2] = NULL;
	test2[0] = "testo";
	// test2[1] = "ta";
	test2[1] = NULL;
	build_or_add_env(test, &env);
	print_env(env);
	printf("\n\n\n\n\n\n\n\n\n");
	remove_env(&env, test2);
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
} */
