/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 15:09:29 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/22 12:07:24 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int		g_status = 0;

void	sigint_handler(int signal)
{
	int status;
	status = 0;
	if(signal== SIGINT)
		status = 130;
	if (g_status == 0)
	{
		printf("\n");
		g_status = status;
		return ;
	}
	printf("\n");
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
	g_status = status;
}

void	set_signal_action(int signal)
{
	// int error_status;
	struct sigaction	act;
	struct sigaction	act_SIGINT;

	// error_status = 0;
	ft_memset(&act, 0, sizeof(act));
	ft_memset(&act_SIGINT, 0, sizeof(act_SIGINT));
	if (signal == 0)
		act.sa_handler = SIG_IGN;
	else
		act.sa_handler = SIG_DFL;
	act_SIGINT.sa_handler = sigint_handler;
	// act_SIGINT.sa_handler = SIG_DFL;
	sigaction(SIGQUIT, &act, NULL);
	sigaction(SIGINT, &act_SIGINT, NULL);
	
}

void	initialise_main(t_data *data, t_env **env, char **envp)
{
	if (!envp[0])
		envp = env_empty();
	build_or_add_env(envp, &(*env), data);
	data->env = (*env);
	data->first = NULL;
	data->current = NULL;
	data->error_status = 0;
	data->old_error_status = 0;
}

void	initialise_on_while(t_data *data, t_env **env)
{
	char	cwd[PATH_MAX];

	data->new_line = 1;
	getcwd(cwd, sizeof(cwd));
	data->PWD = ft_strdup(cwd);
	data->error_status = 0;
	(*env) = data->env;
	set_signal_action(0);
	if(g_status==130)
	{
		printf("entera\n");
		data->error_status=130;
	}
	g_status = 1;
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
	initialise_main(&data, &env, envp);
	while (1)
	{
		initialise_on_while(&data, &env);
		line = readline("Minishell> ");
		g_status = 0;
		if ((line == NULL) || ft_strncmp(line, "exit", 4) == 0)
			ft_exit(1, line, &data);
		add_history(line);
		main_lexxing(line, &data);
		if (data.first)
			ft_free_t_input(data.first);
		data.old_error_status = data.error_status;
		free(line);
		free(data.PWD);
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
