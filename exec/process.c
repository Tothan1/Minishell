/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:57:19 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/24 19:28:00 by lverschu         ###   ########.fr       */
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
		else if (output == -1)
			msg_error = ft_strjoin("Minishell: ", data->current->output);
		perror(msg_error);
		free(msg_error);
		free_all(data, "to_free");
		ft_close(input, output);
		exit(EXIT_FAILURE);
	}
	if (input != 0)
		dup2(input, 0);
	if (output != 1)
		dup2(output, 1);
	redirection_in_child_process(data);
	ft_close(input, output);
	exit(data->error_status);
}

void	child_process(t_data *data, int *pipefd, int nb_command, int len_command)
{
	int	input;
	int	output;

	if (data->current->input != NULL)
		input = open(data->current->input, O_RDONLY);
	else if (nb_command == 1)
	{
		input = 0;
		if (len_command > 1)
			close(pipefd[0]);
	}
	else
		input = pipefd[2];
	if (data->current->output != NULL)
	{
		if (data->current->type_output == APPEND)
			output = open(data->current->output, O_WRONLY | O_APPEND);
		else
			output = open(data->current->output, O_WRONLY | O_TRUNC
					| O_CREAT, 0644);
	}
	else if (nb_command == len_command)
		output = 1;
	else
		output = pipefd[1];
	if (nb_command < len_command)  // Si pas la dernière commande
    {
        if (output != pipefd[1])
            close(pipefd[1]);  // Ferme écriture si on ne l'utilise pas
        close(pipefd[0]);      // Ferme toujours la lecture du pipe courant
    }
    if (nb_command > 1 && input != pipefd[2])  // Si pas la première commande
		close(pipefd[2]);  // Ferme le pipe précédent si on ne l'utilise pas
	manage_input_and_output(data, input, output);
}

void	start_process(t_data *data, int *pipefd, int i)
{
	if (i < pipefd[3] - 1 && pipe(pipefd) == -1)
		error_command(NULL, "Pipe failed\n", 1);
	if (command_cd_export_or_unset(data) && pipefd[3] == 1)
		redirection(data);
	else
	{
		data->pid[i] = fork();
		if (data->pid[i] < 0)
			error_command(NULL, "Fork failed\n", 1);
		if (data->pid[i] == 0)
		{
			set_signal_action(1);
			if (data->current->type_input == HEREDOC)
				main_here_doc(data, data->current->input, pipefd, i + 1);
			else
				child_process(data, pipefd, i + 1, pipefd[3]);
		}
		else
		{
			            // Fermer l'ancien pipe précédent si il existe
            if (i > 0)
                close(pipefd[2]);
            
            // Si on a créé un nouveau pipe
            if (i < pipefd[3] - 1)
            {
                pipefd[2] = pipefd[0];  // Sauvegarder lecture pour le prochain enfant
                close(pipefd[1]);        // Fermer écriture (parent ne l'utilise pas)
            }
			waitpid(data->pid[i], &data->error_status, 0);
		}
	}
}

void	error_status(t_data *data, int len_command)
{
	if (WIFSIGNALED(data->error_status))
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

	data->pid = malloc(sizeof(pid_t) * len_command);
	if(!data->pid)
		return ;
	i = 0;
	pipefd[3] = len_command;
	while (i < pipefd[3])
	{
		start_process(data, pipefd, i);
		if (i < pipefd[3] - 1)
			close(pipefd[1]);
		if (i > 0)
			close(pipefd[2]);
		pipefd[2] = pipefd[0];
		if (access("here_doc.txt", O_RDONLY) == 0)
			unlink("here_doc.txt");
		error_status(data, len_command);
		data->current = data->current->next;
		i++;
	}
	free(data->pid);
	data->pid = NULL;
}
