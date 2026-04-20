/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 13:28:10 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/20 15:57:17 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static int	ft_is_valid_name_char(char c)
{
	if (ft_isalnum(c) || c == '_')
		return (1);
	return (0);
}

static int	ft_var_name_len(char *line)
{
	int	i;

	i = 0;
	while (line[i] && ft_is_valid_name_char(line[i]))
		i++;
	return (i);
}

//reprendre find_in_env dans env.c
static char	*ft_expander(char *to_find, t_env *first, int *line_where)
{
	char	*res;
	t_env	*curr;

	res = ft_strdup("");
	while (first->previous)
		first = first->previous;
	curr = first;
	while (curr)
	{
		if (ft_strncmp(curr->title, to_find, ft_strlen(curr->title)) == 0
			&& ft_strlen(curr->title) == ft_strlen(to_find))
		{
			free(res);
			res = ft_strdup(curr->content);
			(*line_where) += ft_strlen(to_find);
			break ;
		}
		curr = curr->next;
	}
	return (res);
}

static char	*ft_expand_quoted(char *line, int *line_where, int expand, t_env *env)
{
	char	*content;
	char	*tmp;
	char	*to_free;
	int		start;
	t_env	*truc;

	(*line_where)++;
	start = *line_where;
	content = ft_strdup("");
	while (line[*line_where] && line[*line_where] != line[start - 1])
	{
		if (expand && line[*line_where] == '$')
		{
			(*line_where)++;
			to_free = ft_substr(line, (*line_where), ft_var_name_len(&line[*line_where]));
			truc = find_in_env(env, to_free);
			free(to_free);
			to_free = content;
			content = ft_strjoin(content, truc->content);
			free(to_free);
			(*line_where) += ft_var_name_len(&line[*line_where]);
		}
		else
		{
			to_free = ft_substr(line, *line_where, 1);
			tmp = ft_strjoin(content, to_free);
			free(to_free);
			free(content);
			content = tmp;
			(*line_where)++;
		}
	}
	(*line_where)++;
	return (ft_strcpy_d_quote(content));
}

static char	*ft_worder(char *line, int *line_where)
{
	char	*content;
	int		start;

	content = NULL;
	start = (*line_where);
	while (line[*line_where]
		&& !ft_is_space_or_tab(line[*line_where])
		&& !ft_is_quotes(line[*line_where])
		&& line[*line_where] != '$')
		(*line_where)++;
	content = ft_substr(line, start, *line_where - start);
	return (content);
}

char	*ft_str_append(char *s1, char *s2)
{
	char	*res;

	res = ft_strjoin(s1, s2);
	free(s1);
	free(s2);
	return (res);
}

static char	*ft_expander_main2(char *line, int *line_where, t_env *env, t_data *data)
{
	char	*temp;
	char	*temp2;

	if (line[*line_where] == '$')
	{
		(*line_where) += 1;
		if (line[*line_where] == '?')
		{
			temp = ft_itoa(data->error_status);
			(*line_where) += 1;
		}
		else
		{
			temp2 = ft_substr(line, (*line_where), ft_var_name_len(&line[*line_where]));
			temp = ft_expander(temp2, env, line_where);
			free(temp2);
		}
	}
	else if (ft_is_d_quotes(line[*line_where]))
		temp = ft_expand_quoted(line, line_where, 1, env);
	else if (ft_is_s_quotes(line[*line_where]))
		temp = ft_expand_quoted(line, line_where, 0, env);
	else
		temp = ft_worder(line, line_where);
	return (temp);
}

char	*ft_expander_main(char *line, t_env *env, t_data *data)
{
	int		line_where;
	char	*res;

	res = ft_strdup("");
	line_where = 0;
	while (line[line_where])
	{
		res = ft_str_append(res, ft_expander_main2(line, &line_where, env, data));
		if (!res)
			return (NULL);
		if (ft_is_space_or_tab(line[line_where]))
		{
			while (ft_is_space_or_tab(line[line_where]))
				line_where++;
			res = ft_str_append(res, ft_strdup(" "));
		}
	}
	return (res);
}
