/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 17:08:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/07 13:16:39 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexxing.h"
#include "../include/minishell.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	i;
	char	*sub;

	i = 0;
	if (!s)
		return (NULL);
	if (start > ft_strlen(s))
		return (ft_strdup(""));
	if (len > ft_strlen(s + start))
		len = ft_strlen(s + start);
	sub = malloc(sizeof(char) * len + 1);
	if (!sub)
		return (NULL);
	while (i < len)
	{
		sub[i] = s[i + start];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i] != '\0')
		i++;
	return (i);
}

char	*ft_strdup(const char *s)
{
	size_t	len;
	size_t	i;
	char	*s2;

	i = 0;
	len = ft_strlen(s);
	s2 = malloc(len + 1);
	if (!s2)
		return (NULL);
	while (s[i])
	{
		s2[i] = s[i];
		i++;
	}
	s2[i] = '\0';
	return (s2);
}

//finds len until next space/tab/redirect
int	ft_len_finder(char *line)
{
	int	i;

	if (!line)
		return (0);
	i = 0;
	while (line[i] && !ft_is_space_or_tab(line[i]) && !ft_is_redirect(line[i]))
		i++;
	return (i);
}

int	ft_token_list_cleaner(t_token *first)
{
	t_token	*supp;
	t_token	*prev;

	prev = NULL;
	supp = first;
	while (supp)
	{
		prev = supp;
		supp = supp->next;
		prev->type = 0;
		prev->next = NULL;
		free(prev->value);
		free(prev);
	}
	return (0);
}
