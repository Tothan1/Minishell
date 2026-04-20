/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:52:52 by lverschu          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2026/04/20 14:34:40 by tle-rhun         ###   ########.fr       */
=======
/*   Updated: 2026/04/20 14:25:24 by lverschu         ###   ########.fr       */
>>>>>>> main
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

// ft_exit(int status), status est le code d'erreur
// cette fonction clear l'history, ecrit exit, quitte le minishell,
// free line et free la liste chaînée de l'env.

void free_env(t_env *env)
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
	// printf("nb_of_free:%d", i);
}
void free_all(t_data *data)
{
	free_env(data->env);
	free(data->PWD);
}

void	ft_exit(int status, char *line, t_data *data)
{
	free_all(data);
	free(line);
	rl_clear_history();
	write(1, "exit\n", 5);
	exit(status);
}
