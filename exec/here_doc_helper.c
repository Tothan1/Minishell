/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_helper.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 18:38:22 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/09 18:44:55 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	ft_if_expender(t_env *env, char *to_check)
{
	if (find_in_env(env, to_check) != NULL && ft_strlen(find_in_env(env,
				to_check)->title) == ft_strlen(to_check))
		return (1);
	else
		return (0);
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

void	disable_echoctl(void)
{
	struct termios	new_settings;

	tcgetattr(STDIN_FILENO, &new_settings);
	new_settings.c_lflag &= ~ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}
