/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:57:19 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/03 16:50:10 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	redirection(t_command *input)
{
	if (input->command == "echo")
		command_echo(input, input->options);
	else if (input->command == "exit")
		ft_exit(1, input->utils.line);
	else if (input->command == "cd")
		command_cd(input->options [0]);
	else if (input->command == "env")
		print_env(input->utils->env);
	else if (input->command == "export")
		build_or_add_env(input->options, &input->utils->env);
	else if (input->command == "unset")
		remove_env(&input->utils->env, input->options);
	else
		exec_command(input, input->utils->env);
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
	if (WIFEXITED(status))
		exit(WEXITSTATUS(status));
}

void	mainv1(t_command *command){
	int i = 0;
	int		status;
	int len_command;
	len_command = ft_lstsize(command);
	pid_t	pid[len_command];
	while (i < len_command)
	{
		if(i > 0)
			waitpid(pid[i - 1], &status, 0);
		pid[i] = fork();
		if (pid[i] < 0)
			error("Fork failed\n", 1);
		if (pid[i] == 0)
		{
			mainv2(command);
			waitpid(pid[i], &status, 0);
		}
		command = command->next;
		i++;
	}
}