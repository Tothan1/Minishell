/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 17:08:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/07 11:20:34 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

// finds len until next space/tab/redirect
int	ft_len_finder(char *line)
{
	int	i;

	if (!line)
		return (0);
	i = 0;
	while (line[i] && !ft_is_space_or_tab(line[i]) && !ft_is_redirect(line[i])
		&& !ft_is_quotes(line[i]))
		i++;
	return (i);
}

char	*ft_strcpy_d_quote(char *s)
{
	int		i;
	char	*str;
	char	*dup;

	str = (char *)s;
	i = 0;
	while (str[i])
		i++;
	dup = (char *)malloc(sizeof(char) * (i + 3));
	if (dup == NULL)
		return (NULL);
	dup[0] = '"';
	i = 1;
	while (str[i - 1] != '\0')
	{
		dup[i] = str[i - 1];
		i++;
	}
	dup[i] = '"';
	dup[i + 1] = '\0';
	free(s);
	return (dup);
}

void	ft_nothing(int ac, char **av)
{
	// if(ac > 0)
	// {
	// 	if(isatty(STDOUT_FILENO))
	// 		exit(0);
	// }
	(void)ac;
	(void)av;
}
