/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:30:29 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/15 11:24:12 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	**env_empty(void)
{
	char	**envp;
	char	cwd[PATH_MAX];

	getcwd(cwd, sizeof(cwd));
	envp = (char **)malloc(sizeof(char *) * (4));
	envp[0] = ft_strjoin("PWD=", cwd);
	envp[1] = "SHLVL=1";
	envp[2] = ft_strjoin3("_=", cwd, "/./minishell");
	envp[3] = NULL;
	return (envp);
}

t_env	*find_in_env(t_env *env, char *to_find)
{
	if (env == NULL)
		return (NULL);
	while (env->previous != NULL)
		env = env->previous;
	while (ft_strncmp(env->Title, to_find, ft_strlen(env->Title)) != 0
		&& env->next != NULL)
		env = env->next;
	if (ft_strncmp(env->Title, to_find, ft_strlen(env->Title)) == 0)
		return (env);
	else
		return (NULL);
}

void	build_or_add_env(char **to_add, t_env **env)
{
	int		j;
	int		i;
	int		n;
	char	*title;

	j = 0;
	n = 0;
	if (lstlast(*env) != NULL)
		n = lstlast(*env)->index;
	while (to_add != NULL && to_add[j] != NULL)
	{
		i = 0;
		// printf("parsing_export, return:%d\n", parsing_export(to_add, j));
		if (ft_strchr(to_add[j], '=') == NULL || parsing_export(to_add, j))
			break ;
		while (to_add[j][i] != '=')
			i++;
		title = ft_substr(to_add[j], 0, i);
		n++;
		if (find_in_env(*env, title) == NULL)
			lstadd_back(env, lstnew(title, ft_strdup(&to_add[j][i + 1]), n));
		else
		{
			free(find_in_env(*env, title)->content);
			find_in_env(*env, title)->content = ft_strdup(&to_add[j][i + 1]);
			free(title);
		}
		j++;
	}
}

void	remove_env(t_env **env, char **to_remove)
{
	int		j;
	t_env	*tmp;
	t_env	*current;

	j = 0;
	while (to_remove[j] != NULL)
	{
		current = (*env);
		while (current != NULL && ft_strncmp(to_remove[j], current->Title,
				ft_strlen(to_remove[j])) != 0)
			current = current->next;
		if (current != NULL && ft_strncmp(to_remove[j], current->Title,
				ft_strlen(to_remove[j])) == 0)
		{
			tmp = current;
			if (current->previous != NULL)
				current->previous->next = current->next;
			if (current->next != NULL)
				current->next->previous = current->previous;
			if (current == (*env))
				(*env) = (*env)->next;
			free(tmp);
		}
		j++;
	}
}

void	print_env(t_env *env)
{
	int		len;
	int		j;
	t_env	*current;

	len = lstsize(env);
	j = 0;
	current = env;
	while (j < len)
	{
		printf("%d %s=%s\n", current->index, current->Title, current->content);
		// printf("%s=%s", current->Title, current->content);
		if (j + 1 != len)
			printf("\n");
		current = current->next;
		// free(tempstack_a);
		// free(tempstack_b);
		j++;
	}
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