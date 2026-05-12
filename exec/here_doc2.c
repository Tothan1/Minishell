/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 15:20:13 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/12 21:46:06 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static int	ft_if_expender(t_env *env, char *to_check)
{
	if (find_in_env(env, to_check) != NULL && ft_strlen(find_in_env(env,
				to_check)->title) == ft_strlen(to_check))
		return (1);
	else
		return (0);
}

char	*expender_here_doc(t_env *env, char *str, int i)
{
	char	*expand;
	char	*to_check;

	while (str[i] != '$')
		i++;
	expand = ft_substr(str, 0, i);
	while (str[i])
	{
		if (str[i] == '$')
		{
			to_check = ft_substr(str, i + 1, ft_var_name_len(&str[i + 1]));
			if (ft_if_expender(env, to_check))
				expand = ft_str_append(ft_substr(expand, 0, strlen(expand)),
						ft_strdup(find_in_env(env, to_check)->content));
			free(to_check);
			i += ft_var_name_len(&str[i + 1]) + 1;
		}
		else
		{
			expand = ft_str_append(expand, ft_substr(str, i, 1));
			i++;
		}
	}
	return (free(str), expand);
}

void	exec_here_doc(t_data *data, char *all_input_user, int *pipefd)
{
	int	tmp;

	get_next_line(-1);
	data->current->input = ft_strdup("here_doc.txt");
	if (!data->current->input)
		return ;
	tmp = open(data->current->input, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	if (tmp == -1)
		return ;
	ft_putstr_fd(all_input_user, tmp);
	close(tmp);
	free(all_input_user);
	if (data->current->options != NULL)
		manage_input_and_output(data, pipefd, data->exec->len_command);
	else
	{
		if (data->exec->command_parent_in_here_doc == 1)
			close(data->saved_stdin);
		if (data->exec->len_command > 1)
			ft_close(data, pipefd[0], pipefd[1]);
		else
			free_all(data, "to_free");
		exit(0);
	}
}
