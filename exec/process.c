/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:57:19 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/10 05:28:27 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

//ajout des close de fin pour les enfant
void	manage_input_and_output(t_data *data, int input, int output)
{
	char	*msg_error;
	int		enter;

	data->exec->old_stdin = -1;
	data->exec->old_stdout = -1;
	enter = data->exec->command_parent_in_here_doc;
	msg_error = NULL;
	if (enter == 1)
	{
		if (input != 0)
			data->exec->old_stdin = dup(STDIN_FILENO);
		if (output != 1)
			data->exec->old_stdout = dup(STDOUT_FILENO);
	}
	if (input == -1 || output == -1)
	{
		if (input == -1)
			msg_error = ft_strjoin("Minishell: ", data->current->input);
		else if (output == -1)
			msg_error = ft_strjoin("Minishell: ", data->current->output);
		perror(msg_error);
		free(msg_error);
		ft_close(data, input, output);
		exit(EXIT_FAILURE);
	}
	if (input != 0)
		dup2(input, 0);
	if (output != 1)
		dup2(output, 1);
	if (!command_parent(data))
		redirection_in_child_process(data);
	else
		redirection(data);
	ft_close(data, input, output);
	if (enter == 1)
	{
		if (data->exec->old_stdin != -1)
		{
			dup2(data->exec->old_stdin, STDIN_FILENO);
			close(data->exec->old_stdin);
		}
		if (data->exec->old_stdout != -1)
		{
			dup2(data->exec->old_stdout, STDOUT_FILENO);
			close(data->exec->old_stdout);
		}
		return;
	}
	close(STDIN_FILENO);
	close(STDOUT_FILENO);
	close(STDERR_FILENO);
	exit(data->error_status);
}

void	child_process(t_data *data, int *pipefd, int nb_command,
		int len_command)
{
	set_signal_action(1);
	if (data->current->input != NULL)
		data->exec->input = open(data->current->input, O_RDONLY);
	else if (nb_command == 1)
	{
		data->exec->input = 0;
		if (nb_command < len_command)
			close(pipefd[0]);
	}
	else
		data->exec->input = pipefd[2];
	if (data->current->output != NULL)
	{
		if (data->current->type_output == APPEND)
			data->exec->output = open(data->current->output,
					O_WRONLY | O_APPEND);
		else
			data->exec->output = open(data->current->output,
					O_WRONLY | O_TRUNC | O_CREAT, 0644);
	}
	else if (nb_command == len_command)
		data->exec->output = 1;
	else
		data->exec->output = pipefd[1];
	manage_input_and_output(data, data->exec->input, data->exec->output);
}

void	start_process(t_data *data, int *pipefd, int i, pid_t *pid)
{
	struct termios	saved_settings;

	tcgetattr(STDIN_FILENO, &saved_settings);
	data->exec->input = -1;
	data->exec->output = -1;
	data->exec->nb_command = i + 1;
	data->exec->command_parent_in_here_doc = 0;
	if (i < pipefd[3] - 1 && pipe(pipefd) == -1)
		error_command(NULL, "Pipe failed\n", 1);
	data->exec->pipefd = pipefd;
	if (data->current->type_input == HEREDOC)
		set_signal_action(3);
	if (data->current->type_input != HEREDOC && command_parent(data)
		&& pipefd[3] == 1)
		redirection(data);
	else if(data->current->type_input == HEREDOC && command_parent(data))
	{
		data->exec->command_parent_in_here_doc = 1;
		main_here_doc(data, data->current->delimiter, pipefd, i + 1);
	}
	else
	{
		pid[i] = fork();
		if (pid[i] < 0)
			error_command(NULL, "Fork failed\n", 1);
		if (pid[i] == 0)
		{
			if (data->current->type_input == HEREDOC)
				main_here_doc(data, data->current->delimiter, pipefd, i + 1);
			else
				child_process(data, pipefd, i + 1, pipefd[3]);
		}
		else
		{
			waitpid(pid[i], &data->error_status, 0);
			tcsetattr(STDIN_FILENO, TCSANOW, &saved_settings);
		}
	}
}

void	error_status(t_data *data, int len_command)
{
	if (WIFSIGNALED(data->error_status) && ft_strncmp(data->current->options[0],
			"exit", 4) != 0)
	{
		if (len_command == 1 && !command_parent(data)
			&& WIFSIGNALED(data->error_status)
			&& WTERMSIG(data->error_status) == SIGQUIT)
			printf("Quit (core dumped)\n");
		data->error_status = 128 + WTERMSIG(data->error_status);
	}
	else if (data->current->options && ft_strncmp(data->current->options[0],
			"exit", 4) != 0)
		data->error_status = WEXITSTATUS(data->error_status);
}

void	start_exec(t_data *data, int len_command)
{
	int	i;
	int	pipefd[4];

	data->exec->pid = malloc(sizeof(pid_t) * len_command);
	if (!data->exec->pid)
		return ;
	i = 0;
	pipefd[2] = 0;
	pipefd[3] = len_command;
	while (i < pipefd[3])
	{
		start_process(data, pipefd, i, data->exec->pid);
		error_status(data, len_command);
		if (i < pipefd[3] - 1)
			close(pipefd[1]);
		if (i > 0)
			close(pipefd[2]);
		pipefd[2] = pipefd[0];
		if (access("here_doc.txt", O_RDONLY) == 0)
			unlink("here_doc.txt");
		data->current = data->current->next;
		i++;
	}
	free(data->exec->pid);
	data->exec->pid = NULL;
}
