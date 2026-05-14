/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 14:47:08 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/13 19:43:29 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_one_fd_close(int *fd)
{
	if ((*fd) == -1)
		return ;
	close(*fd);
	(*fd) = -1;
}

void	error_input_or_output(t_data *data, int input, int output)
{
	char	*msg_error;

	msg_error = NULL;
	if (input == -1)
		msg_error = ft_strjoin("Minishell: ", data->current->input);
	else if (output == -1)
		msg_error = ft_strjoin("Minishell: ", data->current->output);
	if (!msg_error)
		return ;
	perror(msg_error);
	free(msg_error);
	ft_close(data, input, output);
	exit(EXIT_FAILURE);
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
	else if (data->current->options)
		data->error_status = WEXITSTATUS(data->error_status);
}

int	command_parent(t_data *data)
{
	if (!data->current->options)
		return (0);
	if (((ft_strncmp(data->current->options[0], "cd", 2)) == 0)
		|| ((ft_strncmp(data->current->options[0], "export", 6)) == 0)
		|| (ft_strncmp(data->current->options[0], "unset", 5)) == 0
		|| (ft_strncmp(data->current->options[0], "exit", 4)) == 0)
		return (1);
	else
		return (0);
}

void    ft_close_2(t_data *data, int input, int output)
{
	int	temp;
	int	temp3;
	int	temp2;

    temp = data->exec->pipefd[0];
    temp2 = data->exec->pipefd[1];
    temp3 = data->exec->pipefd[2];
    if (data->exec->pipefd[0] != -1)
        ft_one_fd_close(&data->exec->pipefd[0]);
    if (data->exec->pipefd[1] != -1)
        ft_one_fd_close(&data->exec->pipefd[1]);
    if (data->exec->pipefd[2] != -1 && temp != data->exec->pipefd[2])
        ft_one_fd_close(&data->exec->pipefd[2]);
    if (data->exec->pipefd[1] != 1 && temp2 != 1 && data->exec->command_parent_in_here_doc == 0)
        close(1);
    if (data->exec->pipefd[2] != 0 && temp3 != 0)
        close(0);
    if(input != -1 && input != 0 && input != temp3)
        ft_one_fd_close(&input);
    if(output != -1 && output != 1 && output != temp2)
        ft_one_fd_close(&output);
}

void    ft_close(t_data *data, int input, int output)
{
    if (data->exec->len_command > 1)
        ft_close_2(data, input, output);
    else
    {
        if(output != 1 && output != -1)
            close(output);
        if (output != 1)
            close(1);
        if(input != 0 && input != -1)
            close(input);
        if (input != 0)
            close(0);
    }
    if (data->exec->command_parent_in_here_doc == 0)
        free_all(data, "to_free");
    else
        dup2(data->saved_stdin, STDIN_FILENO);
}
