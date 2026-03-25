/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:30:29 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/03/25 18:25:22 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	build_env(char **envp, t_env **env)
{
	int j = 0;
	// int len = 0;
	int i = 0;
	char * title;

	*env = NULL;
	while(envp[j] != NULL && ft_strchr(envp[j], "=") != NULL)
	{
		i = 0;
		while (envp[j][i]!= '=')
			i++;
		title = ft_substr(envp[j], 0, i);
		lstadd_back( env, lstnew( title, ft_strchr(envp[j], '='), j));
		// free(title);
		j++;
	}
		// printf("env[0]: %s\n", envp[5]);
	// len = lstsize(*env);
	// j=0;
	// 	while (j < len)
	// {
	// 	printf("Maillson de la liste chaînnée  env id: %d titre%s\n", (*env)->index, (*env)->Title);
	// 	(*env) = (*env)->next;
	// 	// free(tempstack_a);
	// 	// free(tempstack_b);
	// 	j++;
	// }
}


/* t_liste	**recover_arg_in_linked_list(char **av, int ac, t_liste **stack_a,
		t_liste **stack_b)
{
	int		a;
	char	*join;
	char	**split;

	*stack_a = NULL;
	*stack_b = NULL;
	join = ft_super_strjoin(ac - 1, &av[1], " ");
	split = ft_split(join, ' ');
	free(join);
	a = 0;
	while (split[a] != NULL)
	{
		lstadd_back(stack_a, lstnew(safe_atoi(split, a, *stack_a), -1));
		a++;
	}
	free_all(split);
	if (a < 2)
	{
		free_liste(*stack_a);
		exit(EXIT_FAILURE);
	}
	return (stack_a);
} */