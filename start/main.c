/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 15:09:29 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/12 20:01:38 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	g_status = 0;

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
	data->saved_stdin = dup(STDIN_FILENO);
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
