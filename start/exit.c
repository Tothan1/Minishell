/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:52:52 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/20 14:25:24 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

// ft_exit(int status), status est le code d'erreur
// cette fonction clear l'history, ecrit exit, quitte le minishell,
// free line et free la liste chaînée de l'env.
void	ft_exit(int status, char *line, t_env *env)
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
	free(line);
	rl_clear_history();
	write(1, "exit\n", 5);
	exit(status);
}
