/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 16:34:59 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/22 11:37:24 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	exec_here_doc(t_data *data, char *all_input_user, int * pipefd, int nb_command)
{
	char	*input;
	int		tmp;

	if(ft_strncmp(all_input_user, data->current->input, ft_strlen(data->current->input)) == 0)
	{
		free(all_input_user);
		all_input_user = ft_substr("",0,1);
	}
	// (void)data;
	// à modifier car ça va enlever la commande et les options de l'here doc donc à voire
	// data->first->input = last_input_user;
	// command_in_env(data->first, data->env);
	input = "here_doc.txt";
	tmp = open(input, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	data->current->input = input;
	ft_putstr_fd(all_input_user, tmp);
	close(tmp);
	// printf("last_input_user:%s\n", last_input_user);
	// printf("all_input_user:%s\n", all_input_user);
	free(all_input_user);
	// printf("%s", data->first->input);
	child_process(data, pipefd, nb_command, pipefd[3]);
	// utiliser la fonction unlink pour supp mon fichier
}
void	main_here_doc(t_data *data, char *delimiter, int * pipefd, int nb_command)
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
		if(ft_strchr(last_input_user, '$') != NULL)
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
