/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:57:19 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/09 12:34:46 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	redirection_in_child_process(t_data *data)
{
	if (ft_strncmp(data->current->options[0], "echo", ft_strlen(data->current->options[0])) == 0)
		command_echo(data->current, &data->current->options[1], data);
	// else if (ft_strncmp(data->current->options[0], "exit", ft_strlen(data->current->options[0])) == 0)
		// ft_exit(1, data->utils->line);
	else if (ft_strncmp(data->current->options[0], "env", ft_strlen(data->current->options[0])) == 0)
		print_env(data->env);
	else if (ft_strncmp(data->current->options[0], "pwd", ft_strlen(data->current->options[0])) == 0)
		command_pwd();
	else
		exec_command(data->current, data->env);
	printf("\n");
	exit(0);
}

void	redirection(t_data *data)
{
	if (ft_strncmp(data->current->options[0], "cd", ft_strlen(data->current->options[0])) == 0)
		command_cd(data->current->options [1]);
	else if (ft_strncmp(data->current->options[0], "export", ft_strlen(data->current->options[0])) == 0)
		build_or_add_env(&data->current->options[1], &data->env);
	else if (ft_strncmp(data->current->options[0], "unset", ft_strlen(data->current->options[0])) == 0)
		remove_env(&data->env, &data->current->options[1]);
}


void	manage_input_and_output(t_data *data, int input, int output)
{
	char	*msg_error;

	msg_error = NULL;
	if (input == -1 || output == -1)
	{
		if (input == -1)
			msg_error = ft_strjoin("Minishell: ", data->first->input);
		else
			msg_error = ft_strjoin("Minishell: ", data->first->output);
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
	redirection_in_child_process(data);
}


void	child_process(t_data *data, int nb_command, int len_command)
{
	int input;
	int output;
	int		pipefd[2];

	if (pipe(pipefd) == -1)
		error_command("Pipe failed\n", 1);

	if(data->first->input!=NULL)
		input = open(data->first->input, O_RDONLY);
	else if(nb_command == 0)
		input = 0;
	else
		input = pipefd[0];
	if(data->first->output!=NULL)
		output = open(data->first->output, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	else if(nb_command == len_command)
		output = 0;
	else
		output = pipefd[1];
	manage_input_and_output(data, input, output);

	// lexing.output = open(lexing.output, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	// if (pid[1] == 0)
	// 	child_process(outfile, pipefd, av, data->envp);
	// close(pipefd[0]);
	// close(pipefd[1]);
	// waitpid(pid[0], NULL, 0);
	// waitpid(pid[1], &status, 0);
	// close(outfile.fd);
	// if (WIFEXITED(status))
		// exit(WEXITSTATUS(status));
}


void	mainv1(t_data *data)
{
	int i = 0;
	int		status;
	int len_command;
	len_command = lstsize2(data->first);
	pid_t	pid[len_command];
	printf("len_command:%d\n", len_command);
	while (i < len_command)
	{
		// if(i > 0)
			// waitpid(pid[i - 1], &status, 0);
		if((ft_strncmp(data->first->options[0], "cd", ft_strlen(data->first->options[0])) == 0)
		|| (ft_strncmp(data->first->options[0], "export", ft_strlen(data->first->options[0])) == 0)
		|| (ft_strncmp(data->first->options[0], "unset", ft_strlen(data->first->options[0])) == 0))
			redirection(data);
		else
		{
			pid[i] = fork();
			if (pid[i] < 0)
				error_command("Fork failed\n", 1);
			if (pid[i] == 0)
				child_process(data, i + 1, len_command);
			waitpid(pid[i], &status, 0);
		}
		// if (ft_strncmp(data->first->current->options[0], "exit", ft_strlen(data->first->current->options[0])) == 0)
			// exit(0);
		// if (WIFEXITED(status))
			// exit(WEXITSTATUS(status));
		data->first = data->first->next;
		i++;
	}
}