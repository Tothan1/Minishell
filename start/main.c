/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 15:09:29 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/11 17:04:44 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int g_status = 0;
void	sigint_handler(int signal)
{
	int	status;

	status = 0;
	if (signal == SIGINT)
		status = 130;
	if (g_status == 0)
	{
		printf("\n");
		g_status = status;
		return ;
	}
	if(g_status !=3)
	{
		printf("\n");
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
	}
	g_status = status;
}

void	sigint_handler_here_doc(int signal)
{
	if (signal == SIGINT)
	{
		printf("^C\n");
		g_status = 130;
	}
}

void	set_signal_action(int signal)
{
	struct sigaction	act;
	struct sigaction	act_sigint;

	ft_memset(&act, 0, sizeof(act));
	ft_memset(&act_sigint, 0, sizeof(act_sigint));
	if(signal == 3)
		g_status = 3;
	if (signal == 2 ||signal == 0 ||signal == 3)
		act.sa_handler = SIG_IGN;
	else
		act.sa_handler = SIG_DFL;
	if( signal == 2)
		act_sigint.sa_handler = sigint_handler_here_doc;
	else
		act_sigint.sa_handler = sigint_handler;
	sigaction(SIGQUIT, &act, NULL);
	sigaction(SIGINT, &act_sigint, NULL);
}

void	initialise_main(t_data *data, t_env **env, char **envp)
{
	t_exec	*exec;

	exec = malloc(sizeof(t_exec));
	if (!exec)
		return ;
	if (!envp[0])
		envp = env_empty();
	build_or_add_env(envp, &(*env), data);
	exec->pid = NULL;
	data->exec = exec;
	data->env = (*env);
	data->first = NULL;
	data->pwd = NULL;
	data->exec->command_parent_in_here_doc = 1;
	data->current = NULL;
	data->exec->pid = NULL;
	data->error_status = 0;
	data->old_error_status = 0;
	data->nb_line = 0;
	data->exec->old_stdin = 0;
	data->exec->old_stdout = 0;
}

void	initialise_on_while(t_data *data, t_env **env)
{
	char	cwd[PATH_MAX];

	data->old_error_status = data->error_status;
	if (data->pwd)
		free(data->pwd);
	data->new_line = 1;
	getcwd(cwd, sizeof(cwd));
	data->pwd = ft_strdup(cwd);
	data->error_status = 0;
	(*env) = data->env;
	set_signal_action(0);
	if (g_status == 130)
		data->old_error_status = 130;
	g_status = 1;
	data->exec->pipefd = NULL;
}

int	main(int ac, char **av, char **envp)
{
	t_env	*env;
	t_data	data;
	char	*line;

	ft_nothing(ac, av);
	env = NULL;
	initialise_main(&data, &env, envp);
	while (1)
	{
		initialise_on_while(&data, &env);
		line = readline("Minishell> ");
		data.nb_line++;
		if (line == NULL)
			ft_exit(data.old_error_status, line, &data, NULL);
		if (g_status == 130)
			data.old_error_status = 130;
		g_status = 0;
		add_history(line);
		data.line = line;
		main_lexxing(line, &data);
		free(line);
	}
	return (0);
}
