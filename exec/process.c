/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:57:19 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/21 11:00:17 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	manage_input_and_output(t_data *data, int input, int output)
{
	char	*msg_error;

	msg_error = NULL;
	if (input == -1 || output == -1)
	{
		if (input == -1)
			msg_error = ft_strjoin("Minishell: ", data->current->input);
		else
			msg_error = ft_strjoin("Minishell: ", data->current->output);
		perror(msg_error);
		free(msg_error);
		exit(EXIT_FAILURE);
	}
	// close(pipefd[fd.nb_dup1]);
	dup2(input, 0);
	dup2(output, 1);
	// close(pipefd[fd.nb_dup2]);
	if (input != 0)
		close(input);
	if (output != 1)
		close(output);
	redirection_in_child_process(data);
	close(input);
	close(output);
	exit(data->error_status);
}

void	child_process(t_data *data, int *pipefd, int nb_command,
		int len_command)
{
	int	input;
	int	output;

	// printf("nb_command%d\n", nb_command);
	if (data->current->input != NULL)
		input = open(data->current->input, O_RDONLY);
	else if (nb_command == 1)
		input = 0;
	else
		input = pipefd[2];
	if (data->current->output != NULL)
	{
		output = open(data->current->output, O_WRONLY | O_TRUNC | O_CREAT,
				0644);
		close(pipefd[1]);
	}
	// else if (nb_command == len_command && ata->current->type_input == APPEND)
	// 
	else if (nb_command == len_command)
		output = 1;
	else
		output = pipefd[1];
	manage_input_and_output(data, input, output);
}
int	command_cd_export_or_unset(t_data *data)
{
	if (((ft_strncmp(data->current->options[0], "cd", 2)) == 0)
		|| ((ft_strncmp(data->current->options[0], "export", 6)) == 0)
		|| (ft_strncmp(data->current->options[0], "unset", 5)) == 0)
		return (1);
	else
		return (0);
}
void	start_process(t_data *data, int *pipefd, int i, pid_t *pid)
{
	int	status;
	
	if (i < pipefd[3] - 1 && pipe(pipefd) == -1)
		error_command(NULL, "Pipe failed\n", 1);
	if (command_cd_export_or_unset(data) && pipefd[3] == 1)
		redirection(data);
	else
	{
		pid[i] = fork();
		if (pid[i] < 0)
			error_command(NULL, "Fork failed\n", 1);
		if (pid[i] == 0)
		{
			set_signal_action(1);
			if (data->current->type_input == HEREDOC)
			{
				printf("enter");
				main_here_doc(data, data->current->input, pipefd, i+1);
			}
			else
				child_process(data, pipefd, i + 1, pipefd[3]);
		}
		else
			waitpid(pid[i], &status, 0);
		data->error_status = status;
	}
}
void error_status(t_data *data, int len_command)
{
	if(WIFSIGNALED(data->error_status))
	{
		if (len_command == 1 && !command_cd_export_or_unset(data)
		&& WIFSIGNALED(data->error_status)
		&& WTERMSIG(data->error_status) == SIGQUIT)
			printf("Quit (core dumped)\n");
		data->error_status = 128 + WTERMSIG(data->error_status);
	}
	else
		data->error_status = WEXITSTATUS(data->error_status);
}
void	start_exec(t_data *data, int len_command)
{
	int		i;
	int		pipefd[4];
	pid_t	pid[len_command];

	i = 0;
	pipefd[3] = len_command;
	//printf("len_command:%d\n", pipefd[3]);
	while (i < pipefd[3])
	{
		start_process(data, pipefd, i, pid);
		if (i < pipefd[3] - 1)
			close(pipefd[1]);
		if (i > 0)
			close(pipefd[2]);
		pipefd[2] = pipefd[0];
		if (access("here_doc.txt", O_RDONLY) == 0)
			unlink("here_doc.txt");
		error_status(data, len_command);
		printf("code de status de la commande actuelle:%d\n", data->old_error_status);
		data->old_error_status = data->error_status;
		// if (WIFEXITED(status))
		// exit(WEXITSTATUS(status));
		data->current = data->current->next;
		i++;
	}
}
