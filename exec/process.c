/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:57:19 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/01 19:14:19 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	redirection(t_command *input, char **envp)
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
		exec_command();
}


void	child_process(t_command *command, char **envp, int fd)
{
	char	*msg_error;

	msg_error = NULL;
	if (fd == -1)
	{
		msg_error = ft_strjoin("Pipex: ", av[fd.nb_tab]);
		perror(msg_error);
		free(msg_error);
		close(fd.fd);
		exit(EXIT_FAILURE);
	}
	close(pipefd[fd.nb_dup1]);
	dup2(fd.fd, fd.nb_dup1);
	dup2(pipefd[fd.nb_dup2], fd.nb_dup2);
	close(pipefd[fd.nb_dup2]);
	close(fd.fd);
	redirection(, envp);
}


void	mainv2(t_command *lexing, char **envp)
{
	int		status;
	int		input;
	pid_t	pid[2];
	int		pipefd[2];

	if (pipe(pipefd) == -1)
		error("Pipe failed\n", 1);
	pid[0] = fork();
	if (pid[0] == 0)
	{
		if(lexing->input!=NULL)
			input = open(lexing->input, O_RDONLY);
		else
			input = 0;
		child_process(command, envp, input);
	}
	pid[1] = fork();
	if (pid[0] < 0 || pid[1] < 0)
		error("Fork failed\n", 1);
	lexing.output = open(lexing.output, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	if (pid[1] == 0)
		child_process(outfile, pipefd, av, envp);
	close(pipefd[0]);
	close(pipefd[1]);
	waitpid(pid[0], NULL, 0);
	waitpid(pid[1], &status, 0);
	close(outfile.fd);
	if (WIFEXITED(status))
		exit(WEXITSTATUS(status));
}

void	mainv1(char **envp){
	int i = 0;
	int		status;
	int len_command;
	len_command = ft_lstsize(command);
	pid_t	pid[len_command];
	while (i < len_command)
	{
		pid[i] = fork();
		if (pid[i] == 0)
		{
			mainv2(command, envp);
			waitpid(pid[i], &status, 0);
		}
		command = command->next;
		i++;
	}
}