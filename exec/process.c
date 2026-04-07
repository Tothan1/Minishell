/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:57:19 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/07 12:23:07 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	redirection(t_command *input)
{
	if (ft_strncmp(input->command, "echo", ft_strlen(input->command)) == 0)
		command_echo(input, input->options);
	// else if (ft_strncmp(input->command, "exit", ft_strlen(input->command)) == 0)
		// ft_exit(1, input->utils->line);
	else if (ft_strncmp(input->command, "cd", ft_strlen(input->command)) == 0)
		command_cd(input->options [1]);
	else if (ft_strncmp(input->command, "env", ft_strlen(input->command)) == 0)
		print_env(input->utils->env);
	else if (ft_strncmp(input->command, "pwd", ft_strlen(input->command)) == 0)
		command_pwd();
	else if (ft_strncmp(input->command, "export", ft_strlen(input->command)) == 0)
		build_or_add_env(input->options, &input->utils->env);
	else if (ft_strncmp(input->command, "unset", ft_strlen(input->command)) == 0)
		remove_env(&input->utils->env, input->options);
	else
		exec_command(input, input->utils->env);
	if((ft_strncmp(input->command, "echo", ft_strlen(input->command)) == 0)
	|| (ft_strncmp(input->command, "env", ft_strlen(input->command)) == 0)
	|| (ft_strncmp(input->command, "pwd", ft_strlen(input->command)) == 0))
	{
		printf("\n");
		exit(0);
	}
}


void	child_process(t_command *command, int input, int output)
{
	char	*msg_error;

	msg_error = NULL;
	
	if (input == -1 || output == -1)
	{
		if (input == -1)
			msg_error = ft_strjoin("Minishell: ", command->input);
		else
			msg_error = ft_strjoin("Minishell: ", command->output);
		perror(msg_error);
		free(msg_error);
		if (input == -1)
			close(input);
		else
			close(output);
		exit(EXIT_FAILURE);
	}
	// close(pipefd[fd.nb_dup1]);
	dup2(0, input);
	dup2(1, output);
	// dup2(pipefd[fd.nb_dup2], fd.nb_dup2);
	// close(pipefd[fd.nb_dup2]);
	close(input);
	close(output);
	redirection(command);
}


void	mainv2(t_command *lexing)
{
	int input;
	int output;
	
	if(lexing->input!=NULL)
		input = open(lexing->input, O_RDONLY);
	else
		input = 0;
	if(lexing->output!=NULL)
		output = open(lexing->output, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	else
		output = 0;
	child_process(lexing, input, output);

	// lexing.output = open(lexing.output, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	// if (pid[1] == 0)
	// 	child_process(outfile, pipefd, av, envp);
	// close(pipefd[0]);
	// close(pipefd[1]);
	// waitpid(pid[0], NULL, 0);
	// waitpid(pid[1], &status, 0);
	// close(outfile.fd);
	// if (WIFEXITED(status))
		// exit(WEXITSTATUS(status));
}

void	mainv1(t_command *command)
{
	int i = 0;
	int		status;
	int len_command;
	len_command = lstsize2(command);
	// printf("len_command:%d\n", len_command);
	pid_t	pid[len_command];
	while (i < len_command)
	{
		if(i > 0)
			waitpid(pid[i - 1], &status, 0);
		if((ft_strncmp(command->command, "cd", ft_strlen(command->command)) == 0)
		|| (ft_strncmp(command->command, "export", ft_strlen(command->command)) == 0)
		|| (ft_strncmp(command->command, "unset", ft_strlen(command->command)) == 0))
			redirection(command);
		else
		{
			pid[i] = fork();
			if (pid[i] < 0)
			error_command("Fork failed\n", 1);
			if (pid[i] == 0)
			mainv2(command);
			waitpid(pid[i], &status, 0);
		}
		// if (ft_strncmp(command->command, "exit", ft_strlen(command->command)) == 0)
			// exit(0);
		// if (WIFEXITED(status))
			// exit(WEXITSTATUS(status));
		command = command->next;
		i++;
	}
}