/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:57:19 by tle-rhun          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2026/04/15 17:29:51 by tle-rhun         ###   ########.fr       */
=======
/*   Updated: 2026/04/15 17:25:40 by lverschu         ###   ########.fr       */
>>>>>>> origin/Lucien-Parsing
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
		if (input == -1)
			close(input);
		else
			close(output);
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
	else if (nb_command == len_command)
		output = 1;
	else
		output = pipefd[1];
	manage_input_and_output(data, input, output);
}
int	command_cd_export_or_unset(t_data *data)
{
	if ((ft_strncmp(data->current->options[0], "cd",
				ft_strlen(data->current->options[0])) == 0)
		|| (ft_strncmp(data->current->options[0], "export",
				ft_strlen(data->current->options[0])) == 0)
		|| (ft_strncmp(data->current->options[0], "unset",
				ft_strlen(data->current->options[0])) == 0))
		return (1);
	else
		return (0);
}
int	start_process(t_data *data, int *pipefd, int i, pid_t *pid)
{
	int	status;

	status = 0;
	if (i < pipefd[3] - 1)
	{
		if (pipe(pipefd) == -1)
			error_command(NULL, "Pipe failed\n", 1);
	}
	if (command_cd_export_or_unset(data))
		redirection(data);
	else
	{
		pid[i] = fork();
		if (pid[i] < 0)
			error_command(NULL, "Fork failed\n", 1);
		if (pid[i] == 0)
		{
			if (data->current->type_input == HEREDOC)
				main_here_doc(data, data->current->input);
			else
				child_process(data, pipefd, i + 1, pipefd[3]);
		}
		waitpid(pid[i], &status, 0);
	}
	return (status);
}

void	start_exec(t_data *data, int len_command)
{
	int		i;
	int		pipefd[4];
	int		status;
	pid_t	pid[pipefd[3]];

	i = 0;
	pipefd[3] = len_command;
	printf("len_command:%d\n", pipefd[3]);
	while (i < pipefd[3])
	{
		status = start_process(data, pipefd, i, pid);
		if (i < pipefd[3] - 1)
			close(pipefd[1]);
		if (i > 0)
			close(pipefd[2]);
		pipefd[2] = pipefd[0];
		if (access("here_doc.txt", O_RDONLY) == 0)
			unlink("here_doc.txt");
		if (WIFSIGNALED(status) && WTERMSIG(status) == SIGQUIT)
			printf("Quit (core dumped)\n");
		// if (WIFEXITED(status))
		// exit(WEXITSTATUS(status));
		data->current = data->current->next;
		i++;
	}
}
