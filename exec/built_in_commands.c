/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in_commands.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 16:55:18 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/07 15:28:52 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	command_cd(char *path)
{
	// printf("%s", path);
	if(chdir(path) != 0)
		error_command(ft_strjoin3("cd: ", path, ": No such file or directory"), 1);
	
	// chdir(path);
	}
void	print_env(t_env *env)
{
	int len = 0;
	int j;
	len = lstsize(env);
	j=0;
	while (j < len)
	{
		printf("%s=%s\n", env->Title, env->content);
		env = env->next;
		// free(tempstack_a);
		// free(tempstack_b);
		j++;
	}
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

void command_pwd(void)
{
	char cwd[PATH_MAX];
	getcwd(cwd, sizeof(cwd));
	printf("%s", cwd);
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
