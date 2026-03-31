/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in_commands.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 16:55:18 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/03/31 16:53:02 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	command_cd(char *path)
{
	if(chdir(path) != 0)
		error_command("No such file or directory", 1);
}
void	print_env(t_env *env)
{
	int len = 0;
	int j;
	len = lstsize(env);
	j=0;
	while (j < len)
	{
		printf("%s%s\n", env->Title, env->content);
		env = env->next;
		// free(tempstack_a);
		// free(tempstack_b);
		j++;
	}
}

void	remove_env(t_env **env, char *to_remove)
{
	int len = 0;

	while( ft_strncmp(to_remove, (*env)->Title, ft_strlen(to_remove))!=0 && lstsize(*env)!=len)
	{
		(*env) = (*env)->next;
		len++;
	}
	if(lstsize(*env) < len)
	{
		free(*env);
		(*env)->previous->next = (*env)->next;
		(*env)->next->previous = (*env)->previous;
	}
}
void	add_env(t_env *env, char **options)
{
	build_env(options, &env);
	// int i = 0;
	// int j = 0;
	// while(ft_strchr(options[j], "=") != NULL)
	// {
	// 	i = 0;
	// 	while (options[j][i]!= '=')
	// 		i++;
	// 	title = ft_substr(envp[j], 0, i);
	// 	lstadd_back( env, lstnew( title, ft_strchr(envp[j], '='), j));
	// 	// free(title);
	// 	j++;
	// }
}

void	command_echo(t_command *command, char **print)
{
	int	j;

	j = 0;

	if (ft_strncmp(command->options [0], "-n", 2) == 0)
		command->utils->new_line = 0;

	while (print[j] != NULL)
	{
		ft_putstr_fd(print[j], 1);
		j++;
	}
}

/* void	command_echo(t_command command)
{
	int	i;
	int	j;

	j = 0;
	if (command.options [0] == "-n")
		command->utils.new_line = 0;

	while (command.options[j] != NULL)
	{
		i = 0;
		while (command.options[j][i])
		{
			write(command.output, &command.options[j][i],1);
			i++;
		}
		j++;
	}
} */
