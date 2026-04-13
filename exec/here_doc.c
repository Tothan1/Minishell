/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 16:34:59 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/13 16:28:03 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	exec_here_doc(t_data *data, char **input_user)
{
	(void)data;
	// à modifier car ça va enlever la commande et les options de l'here doc donc à voire
	data->first->options = input_user;
	exec_command(data->first, data->env);
	exit(1);
}

void	main_here_doc(t_data *data, char *delimiter)
{
	char *line;
	char **input_user;
	int i = 2;

	line = readline(">");
	input_user = (char **)malloc(sizeof(char *) * (2));
	input_user[0] = line;
	input_user[1] = NULL;
	while (ft_strncmp(line, delimiter, ft_strlen(delimiter)) != 0)
	{
		// ft_free_t_input(data.first);
		// free(line);
		line = readline(">");
		input_user = realloc(input_user, i + 1);
		input_user[i] = ft_strdup(line);
		input_user[i + 1] = NULL;
		i++;
		free(line);
	}
	exec_here_doc(data, input_user);
}
