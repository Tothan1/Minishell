/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_helper.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 15:08:49 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/12 21:47:22 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*exphlp_quoted(char *line, int *line_where, char *content, t_env *env)
{
	char	*to_free;
	t_env	*truc;

	(*line_where)++;
	to_free = ft_substr(line, (*line_where),
			ft_var_name_len(&line[*line_where]));
	truc = find_in_env(env, to_free);
	free(to_free);
	if (!truc)
	{
		truc = ft_new_t_env();
		if (!truc)
			return (NULL);
	}
	to_free = content;
	content = ft_strjoin(content, truc->content);
	if (!content)
		return (free(to_free), free(truc->content), NULL);
	if (truc->index == -1)
		free(truc);
	free(to_free);
	(*line_where) += ft_var_name_len(&line[*line_where]);
	return (content);
}

char	*exphlp_quoted_nodollar(char *line, int *line_where, char *content)
{
	char	*to_free;
	char	*tmp;

	to_free = ft_substr(line, *line_where, 1);
	tmp = ft_strjoin(content, to_free);
	if (!tmp)
		return (free(to_free), free(content), NULL);
	free(to_free);
	free(content);
	content = tmp;
	(*line_where)++;
	return (content);
}

int	ft_is_valid_name_char(char c)
{
	if (ft_isalnum(c) || c == '_')
		return (1);
	return (0);
}

int	ft_var_name_len(char *line)
{
	int	i;

	i = 0;
	while (line[i] && ft_is_valid_name_char(line[i]))
		i++;
	return (i);
}

char	*ft_str_append(char *s1, char *s2)
{
	char	*res;

	res = ft_strjoin(s1, s2);
	free(s1);
	free(s2);
	if (!res)
		return (NULL);
	return (res);
}
