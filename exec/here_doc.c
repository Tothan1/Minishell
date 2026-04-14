/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 16:34:59 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/14 14:39:52 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	exec_here_doc(t_data *data, char *last_input_user, char * all_input_user)
{
	// (void)data;
	// à modifier car ça va enlever la commande et les options de l'here doc donc à voire
	// data->first->input = last_input_user;
	// exec_command(data->first, data->env);
	char *input;
	int tmp;
	input = "here_doc.txt";
	tmp = open(input, O_WRONLY | O_TRUNC | O_CREAT,
				0644);
	data->current->input = input;
	ft_putstr_fd(all_input_user, tmp);
	close(tmp);
	// printf("last_input_user:%s\n", last_input_user);
	// printf("all_input_user:%s\n", all_input_user);
	free(last_input_user);
	free(all_input_user);
	// printf("%s", data->first->input);
	child_process(data, NULL, 1, 1);
	// utiliser la fonction unlink pour supp mon fichier
	exit (1);
}
void	main_here_doc(t_data *data, char *delimiter)
{
	char	*last_input_user;
	char	*all_input_user;
	char	*tmp;


	ft_putchar_fd('>', 0);
	last_input_user = get_next_line(0);
	all_input_user = ft_strjoin(last_input_user, "");
	while (ft_strncmp(last_input_user, delimiter, ft_strlen(delimiter)) != 0)
	{
		free(last_input_user);
		ft_putchar_fd('>', 0);
		last_input_user = get_next_line(0);
		tmp = all_input_user;
		if(ft_strncmp(last_input_user, delimiter, ft_strlen(delimiter)) != 0)
		{
			all_input_user = ft_strjoin(tmp, last_input_user);
			free(tmp);
		}
	}
	// get_next_line(-1);
	exec_here_doc(data, last_input_user, all_input_user);
}