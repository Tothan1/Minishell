/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:52:52 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/08 15:34:09 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	free_env(t_env *env)
{
	t_env	*tmp;
	int		i;

	i = 1;
	while (env->previous != NULL)
		env = env->previous;
	while (env != NULL)
	{
		tmp = env;
		free(env->title);
		free(env->content);
		env = env->next;
		free(tmp);
		i++;
	}
}

void	free_all(t_data *data, char *in_child_process)
{
	if (in_child_process)
		ft_free_t_input(data->first);
	free_env(data->env);
	free(data->pwd);
	if (data->exec->pid)
		free(data->exec->pid);
	if (in_child_process)
		free(data->exec);
	else
		data->exec->pid = NULL;
}

void	ft_exit(long status, char *line, t_data *data, char *error)
{
	char	*join;

	if(data->exec->pipefd && data->exec->pipefd[3]>1)
		return;
	free(line);
	rl_clear_history();
	write(1, "exit\n", 5);
	if (error)
	{
		join = ft_strjoin(error, ": numeric argument required");
		msg_error("exit", join);
		free(join);
	}
	free_all(data, "to free");
	exit(status);
}
