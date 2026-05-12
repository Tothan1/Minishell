/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 16:34:59 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/12 21:46:44 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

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
		if (data->exec->command_parent_in_here_doc == 1)
			close(data->saved_stdin);
		exit(130);
	}
	if (!last_input_user)
	{
		printf("\n");
		temp = ft_itoa(data->nb_line);
		join3 = ft_strjoin3("here-document at line ", temp,
				" delimited by end-of-file (wanted `");
		join = ft_strjoin(delimiter, "')");
		join5 = ft_str_append(join3, join);
		msg_error("warning", join5);
		return (free(temp), free(join5), 1);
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
	char	*tmp;
	char	*all_input_user;
	char	*last_input_user;

	disable_echoctl();
	all_input_user = ft_substr("", 0, 1);
	last_input_user = ft_substr("", 0, 1);
	while (i == 0 || !is_delimiter(last_input_user, delimiter))
	{
		free(last_input_user);
		ft_putstr_fd("> ", 0);
		last_input_user = get_next_line(0);
		if (verif_signal(data, all_input_user, last_input_user, delimiter) == 1)
			break ;
		if (ft_strchr(last_input_user, '$') != NULL)
			last_input_user = expender_here_doc(data->env, last_input_user, 0);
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

void	main_here_doc(t_data *data, char **delimiter, int *pipefd)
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
	if (!data->current->options)
	{
		free(all_input_user);
		all_input_user = ft_substr("", 0, 1);
	}
	exec_here_doc(data, all_input_user, pipefd);
}
