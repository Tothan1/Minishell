/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:57:19 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/14 17:08:17 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	end_exec(t_data *data, int input, int output)
{
	int	enter;

	enter = data->exec->command_parent_in_here_doc;
	if (input == -1 || output == -1)
		error_input_or_output(data, input, output);
	if (input != 0)
		dup2(input, 0);
	if (output != 1)
		dup2(output, 1);
	if (!command_parent(data))
		redirection_in_child_process(data);
	else
		redirection(data);
	ft_close(data, input, output);
	if (enter == 0)
		exit(data->error_status);
}

void	manage_input_and_output(t_data *data, int *pipefd, int len_command)
{
	set_signal_action(1);
	if (data->current->input != NULL)
		data->exec->input = open(data->current->input, O_RDONLY);
	else if (data->exec->nb_command == 1)
	{
		data->exec->input = 0;
		if (data->exec->nb_command < len_command)
			ft_one_fd_close(&pipefd[0]);
	}
	else
		data->exec->input = pipefd[2];
	if (data->current->output != NULL)
	{
		if (data->current->type_output == APPEND)
			data->exec->output = open(data->current->output,
					O_WRONLY | O_APPEND);
		else
			data->exec->output = open(data->current->output, O_WRONLY | O_TRUNC,
					0644);
	}
	else if (data->exec->nb_command == len_command)
		data->exec->output = 1;
	else
		data->exec->output = pipefd[1];
	end_exec(data, data->exec->input, data->exec->output);
}

void	child_process(t_data *data, int *pipefd, pid_t *pid,
		struct termios saved_settings)
{
	pid[data->exec->nb_command - 1] = fork();
	if (pid[data->exec->nb_command - 1] < 0)
		error_command(NULL, "Fork failed\n", 1);
	if (pid[data->exec->nb_command - 1] == 0)
	{
		if (data->current->type_input == HEREDOC)
			main_here_doc(data, data->current->delimiter, pipefd);
		else
			manage_input_and_output(data, pipefd, data->exec->len_command);
	}
	else
	{
		waitpid(pid[data->exec->nb_command - 1], &data->error_status, 0);
		tcsetattr(STDIN_FILENO, TCSANOW, &saved_settings);
	}
}

void	start_process(t_data *data, int *pipefd, pid_t *pid, int len_command)
{
	struct termios	saved_settings;

	tcgetattr(STDIN_FILENO, &saved_settings);
	data->exec->input = -1;
	data->exec->output = -1;
	data->exec->command_parent_in_here_doc = 0;
	if (data->exec->nb_command < len_command && pipe(pipefd) == -1)
		error_command(NULL, "Pipe failed\n", 1);
	//printf("pipefd[0] = %d | pipefd[1] = %d | pipefd[2] = %d |\n", pipefd[0], pipefd[1], pipefd[2]);
	data->exec->pipefd = pipefd;
	if (data->current->type_input == HEREDOC)
		set_signal_action(3);
	if (data->current->type_input != HEREDOC && command_parent(data)
		&& len_command == 1)
		redirection(data);
	else if (data->current->type_input == HEREDOC && command_parent(data)
		&& data->exec->len_command == 1)
	{
		data->exec->command_parent_in_here_doc = 1;
		data->saved_stdin = dup(STDIN_FILENO);
		main_here_doc(data, data->current->delimiter, pipefd);
	}
	else
		child_process(data, pipefd, pid, saved_settings);
}

void	start_exec(t_data *data, int len_command)
{
	int	pipefd[3];

	pipefd[0] = -1;
	pipefd[1] = -1;
	data->exec->len_command = len_command;
	data->exec->pid = malloc(sizeof(pid_t) * len_command);
	if (!data->exec->pid)
		return ;
	pipefd[2] = 0;
	data->exec->nb_command = 1;
	while (data->exec->nb_command - 1 < len_command)
	{
		start_process(data, pipefd, data->exec->pid, len_command);
		error_status(data, len_command);
		if (data->exec->nb_command < len_command && pipefd[1] != -1)
			ft_one_fd_close(&pipefd[1]);
		if (data->exec->nb_command - 1 > 0 && pipefd[2] != -1)
			close(pipefd[2]);
		pipefd[2] = pipefd[0];
		data->current = data->current->next;
		data->exec->nb_command++;
	}
	if (access("here_doc.txt", O_RDONLY) == 0)
		unlink("here_doc.txt");
	free(data->exec->pid);
	data->exec->pid = NULL;
}
