/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 16:34:59 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/13 19:15:02 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	exec_here_doc(t_data *data, char *input_user)
{
	(void)data;
	// à modifier car ça va enlever la commande et les options de l'here doc donc à voire
	data->first->input = input_user;
	exec_command(data->first, data->env);
	exit(1);
}
int find_last_case_split(char **split)
{
	int size;

	size = 0;
	while (split[size + 1] != NULL)
		size++;
	return(size);
}
void	main_here_doc(t_data *data, char *delimiter)
{
	char	*input_user;
	char **split;
	char	*last_input_user;


	ft_putchar_fd('>', 0);
	input_user = get_next_line(0);
	split = ft_split(input_user, '>');
	last_input_user = split[0];
	while (ft_strncmp(last_input_user, delimiter, ft_strlen(delimiter)) != 0)
	{
		// ft_free_t_input(data.first);
		ft_putchar_fd('>', 0);
		input_user = get_next_line(0);
		split = ft_split(input_user, '>');
		last_input_user = split[find_last_case_split(split)];
		free(split);
	}
	exec_here_doc(data, input_user);
}
// faire un gnnl de 0