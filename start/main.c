/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 15:09:29 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/17 16:09:33 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"


void sigint_handler(int signal)
{
	if (signal == SIGINT)
	{
		printf("\nr");
		rl_on_new_line(); 
		rl_replace_line("", 0);
		rl_redisplay();
	}
}
void sigint_handler2(int signal)
{
	if (signal == SIGINT)
		printf("\n");
}

void	set_signal_action_sigint(int from)
{
	struct sigaction	act_SIGINT;

	ft_memset(&act_SIGINT, 0, sizeof(act_SIGINT));
	if (from == 0)
		act_SIGINT.sa_handler = sigint_handler;
	else
		act_SIGINT.sa_handler = sigint_handler2;
	sigaction(SIGINT, &act_SIGINT, NULL);
}

void	set_signal_action_sigquit(int from)
{
	struct sigaction	act;

	ft_memset(&act, 0, sizeof(act));
	if (from == 0)
		act.sa_handler = SIG_IGN;
	else
		act.sa_handler = SIG_DFL;
	sigaction(SIGINT, &act, NULL);
}

void	initialise_main(t_data *data, t_env **env, char **envp)
{
	if (!envp[0])
		envp = env_empty();
	build_or_add_env(envp, &(*env));
	data->env = (*env);
	data->first = NULL;
	data->current = NULL;
}

// FINIR CE MAIN
int	main(int ac, char **av, char **envp)
{
	t_env	*env;
	t_data	data;
	char	*line;

	(void)ac;
	(void)av;
	env = NULL;
	set_signal_action_sigint(0);
	set_signal_action_sigquit(0);
	initialise_main(&data, &env, envp);
	while (1)
	{
		line = readline("Minishell>");
		if ((line == NULL) || ft_strncmp(line, "exit", 4) == 0)
			ft_exit(1, line, env);
		add_history(line);
		main_lexxing(line, &data);
		ft_free_t_input(data.first);
		env = data.env;
		free(line);
	}
	return (0);
}

/*
int	main(int ac, char **av, char **envp)
{
	t_utils	utils;
	t_env	*env;
	t_input command;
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
		env = utils.env;  // resynchronise la tête
		add_history(utils.line);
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
		start_exec(&command);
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
}*/
