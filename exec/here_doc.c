/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 16:34:59 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/07 12:01:27 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static int	ft_if_expender(t_env *env, char *to_check)
{
	if (find_in_env(env, to_check) != NULL
		&& ft_strlen(find_in_env(env, to_check)->title)
		== ft_strlen(to_check))
		return (1);
	else
		return (0);
}

char	*expender_here_doc(t_env *env, char *str)
{
	int		i;
	char	*expand;
	char	*to_check;

	i = 0;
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


int	is_delimiter(char *last_input_user, char *delimiter)
{
	if (ft_strncmp(last_input_user, delimiter, ft_strlen(delimiter)) == 0)
	{
		if (ft_strlen(delimiter) == ft_strlen(last_input_user) - 1)
			return (1);
		else
			return (0);
	}
	else
		return (0);
}

void	exec_here_doc(t_data *data, char *all_input_user, int *pipefd,
		int nb_command)
{
	int	tmp;
	int	i;

	i = 0;
	while (data->current->delimiter[i + 1] != NULL)
		i++;
	get_next_line(-1);
	if (is_delimiter(all_input_user, data->current->delimiter[i]))
	{
		free(all_input_user);
		all_input_user = ft_substr("", 0, 1);
	}
	data->current->input = ft_strdup("here_doc.txt");
	tmp = open(data->current->input, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	ft_putstr_fd(all_input_user, tmp);
	close(tmp);
	free(all_input_user);
	if (data->current->options != NULL)
		child_process(data, pipefd, nb_command, pipefd[3]);
	else
	{
		free_all(data, "to_free");
		exit(0);
	}
}

char	*fill_delimiter(t_data *data, char *delimiter)
{
	char	*tmp;
	char	*all_input_user;
	char	*last_input_user;

	ft_putchar_fd('>', 0);
	last_input_user = get_next_line(0);
	if (ft_strchr(last_input_user, '$') != NULL)
		last_input_user = expender_here_doc(data->env, last_input_user);
	all_input_user = ft_strdup(last_input_user);
	while (!is_delimiter(last_input_user, delimiter))
	{
		free(last_input_user);
		ft_putchar_fd('>', 0);
		last_input_user = get_next_line(0);
		if (ft_strchr(last_input_user, '$') != NULL)
			last_input_user = expender_here_doc(data->env, last_input_user);
		if (!is_delimiter(last_input_user, delimiter))
		{
			tmp = all_input_user;
			all_input_user = ft_strjoin(tmp, last_input_user);
			free(tmp);
		}
	}
	free(last_input_user);
	return (all_input_user);
}

void	main_here_doc(t_data *data, char **delimiter, int *pipefd,
		int nb_command)
{
	char	*all_input_user;
	int		i;

	i = 0;
	while (delimiter[i] != NULL)
	{
		all_input_user = fill_delimiter(data, delimiter[i]);
		if (delimiter[i + 1] != NULL)
		{
			free(all_input_user);
			all_input_user = NULL;
		}
		i++;
	}
	exec_here_doc(data, all_input_user, pipefd, nb_command);
}
