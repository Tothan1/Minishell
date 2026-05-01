/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 16:34:59 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/22 17:34:32 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	exec_here_doc(t_data *data, char *all_input_user,
		int *pipefd, int nb_command)
{
	int		tmp;

	get_next_line(-1);
	if(ft_strncmp(all_input_user, data->current->input, ft_strlen(data->current->input)) == 0)
	{
		free(all_input_user);
		all_input_user = ft_substr("",0,1);
	}
	free(data->current->input);
	data->current->input = ft_strdup("here_doc.txt");
	tmp = open(data->current->input, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	ft_putstr_fd(all_input_user, tmp);
	close(tmp);
	free(all_input_user);
	if(data->current->options != NULL)
		child_process(data, pipefd, nb_command, pipefd[3]);
	else
	{
		free_all(data, "to_free");
		exit(0);
	}
}

void	main_here_doc(t_data *data, char *delimiter,
		int *pipefd, int nb_command)
{
	char	*last_input_user;
	char	*all_input_user;
	char	*tmp;

	ft_putchar_fd('>', 0);
	last_input_user = get_next_line(0);
	if(ft_strchr(last_input_user, '$') != NULL)
		last_input_user = expender(data->env, last_input_user);
	all_input_user = ft_strdup(last_input_user);
	while (ft_strncmp(last_input_user, delimiter, ft_strlen(delimiter)) != 0)
	{
		free(last_input_user);
		ft_putchar_fd('>', 0);
		last_input_user = get_next_line(0);
		if (ft_strchr(last_input_user, '$') != NULL)
			last_input_user = expender(data->env, last_input_user);
		if (ft_strncmp(last_input_user, delimiter, ft_strlen(delimiter)) != 0)
		{
			tmp = all_input_user;
			all_input_user = ft_strjoin(tmp, last_input_user);
			free(tmp);
		}
	}
	free(last_input_user);
	exec_here_doc(data, all_input_user, pipefd, nb_command);
}
