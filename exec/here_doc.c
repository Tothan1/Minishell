/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 16:34:59 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/12 14:45:27 by lverschu         ###   ########.fr       */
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
		int len_command)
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
		child_process(data, pipefd, len_command);
	else
	{
		if(len_command > 1)
			ft_close(data, pipefd[0], pipefd[1]);
		else
		{
			close(data->saved_stdin);
			free_all(data, "to_free");
		}
		exit(0);
	}
}

int	verif_signal(t_data *data, char *all_input_user, char *last_input_user,
		char *delimiter)
{
	char	*join3;
	char	*join5;
	char	*join;
	char	*temp;

	if (g_status == 130)
	{
		free(all_input_user);
		free_all(data, "to_free");
		exit(130);
	}
	if (!last_input_user)
	{
		printf("\n");
		temp = ft_itoa(data->nb_line);
		join3 = ft_strjoin3("here-document at line ", temp,
				" delimited by end-of-file (wanted `");
		free(temp);
		join = ft_strjoin(delimiter, "')");
		join5 = ft_str_append(join3, join);
		msg_error("warning", join5);
		return (free(join5), 1);
	}
	return (0);
}
void	disable_echoctl(void)
{
	struct termios	new_settings;

	tcgetattr(STDIN_FILENO, &new_settings);
	new_settings.c_lflag &= ~ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}
char	*fill_delimiter(t_data *data, char *delimiter, int i)
{
	char			*tmp;
	char			*all_input_user;
	char			*last_input_user;
	
	disable_echoctl();
	all_input_user = ft_substr("", 0, 1);
	last_input_user = ft_substr("", 0, 1);
	while ((i = 0) || (!is_delimiter(last_input_user, delimiter)))
	{
		free(last_input_user);
		ft_putchar_fd('>', 0);
		last_input_user = get_next_line(0);
		if (verif_signal(data, all_input_user, last_input_user, delimiter) == 1)
			break ;
		if (ft_strchr(last_input_user, '$') != NULL)
			last_input_user = expender_here_doc(data->env, last_input_user);
		if (!is_delimiter(last_input_user, delimiter))
		{
			tmp = all_input_user;
			all_input_user = ft_strjoin(tmp, last_input_user);
			free(tmp);
		}
		i++;
	}
	return (free(last_input_user), all_input_user);
}

void	main_here_doc(t_data *data, char **delimiter, int *pipefd,
		int len_command)
{
	char	*all_input_user;
	int		i;
	int		enter_on_while;

	i = 0;
	set_signal_action(2);
	while (delimiter[i] != NULL)
	{
		enter_on_while = 0;
		all_input_user = fill_delimiter(data, delimiter[i], enter_on_while);
		if (delimiter[i + 1] != NULL)
		{
			free(all_input_user);
			all_input_user = NULL;
		}
		i++;
	}
	if(!data->current->options)
	{
		free(all_input_user);
		all_input_user = ft_substr("", 0, 1);
	}
	exec_here_doc(data, all_input_user, pipefd, len_command);
}
