/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 13:28:10 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/02 18:17:31 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

//reprendre find_in_env dans env.c
static char	*ft_expander(char *to_find, t_env *first, int *line_where)
{
	char	*res;
	t_env	*curr;

	while (first->previous)
		first = first->previous;
	curr = first;
	while (curr)
	{
		if (ft_strncmp(curr->title, to_find, ft_strlen(curr->title)) == 0
			&& ft_strlen(curr->title) == ft_strlen(to_find))
		{
			res = ft_strdup(curr->content);
			(*line_where) += ft_strlen(to_find);
			return (free(to_find), res);
		}
		curr = curr->next;
	}
	(*line_where) += ft_strlen(to_find);
	printf("line_where = |%d|\n", (*line_where));
	free(to_find);
	return (NULL);
}

static char	*ft_expand_quoted(char *line, int *line_where, int exp, t_env *env)
{
	char	*content;
	int		start;

	(*line_where)++;
	start = *line_where;
	content = ft_strdup("");
	while (line[*line_where] && line[*line_where] != line[start - 1])
	{
		if (exp == 34 && line[*line_where] == '$')
			content = exphlp_quoted(line, line_where, content, env);
		else
			content = exphlp_quoted_nodollar(line, line_where, content);
		if (!content)
			return (NULL);
	}
	(*line_where)++;
	return (ft_strcpy_d_quote(content));
}

static char	*ft_heredoc_expd(char *line, int *lw)
{
	char	*res;
	int		start;

	res = strdup("<< ");
	(*lw) += 2;
	while (line[*lw] && ft_is_space_or_tab(line[*lw]))
		(*lw)++;
	start = (*lw);
	while (line[*lw] && !ft_is_redirect(line[*lw]
			&& !ft_is_space_or_tab(line[*lw])))
		(*lw)++;
	res = ft_str_append(res, ft_substr(line, start, *lw - start));
	return (res);
}

static char	*ft_worder(char *line, int *line_where)
{
	char	*content;
	int		start;

	content = NULL;
	if (ft_strncmp(&line[*line_where], "<<", 2) == 0)
		return (ft_heredoc_expd(line, line_where));
	start = (*line_where);
	while (line[*line_where]
		&& !ft_is_space_or_tab(line[*line_where])
		&& !ft_is_quotes(line[*line_where])
		&& line[*line_where] != '$')
		(*line_where)++;
	content = ft_substr(line, start, *line_where - start);
	return (content);
}

static char	*ft_expander_nxt(char *line, int *lw, t_env *env, t_data *data)
{
	char	*temp;

	if (line[*lw] == '$')
	{
		(*lw) += 1;
		if (line[*lw] == '?')
		{
			temp = ft_itoa(data->old_error_status);
			(*lw) += 1;
		}
		else if (ft_is_quotes(line[*lw]))
			temp = ft_expand_quoted(line, lw, line[*lw], env);
		else if (!ft_is_valid_name_char(line[*lw]))
			temp = ft_substr(line, (*lw) - 1, 2);
		else
			temp = ft_expander(ft_substr(line, (*lw),
						ft_var_name_len(&line[*lw])), env, lw);
	}
	else if (ft_is_quotes(line[*lw]))
		temp = ft_expand_quoted(line, lw, line[*lw], env);
	else
		temp = ft_worder(line, lw);
	return (temp);
}

char	*ft_expander_main(char *line, t_env *env, t_data *data)
{
	int		line_where;
	char	*res;

	if (!ft_quote_check(line))
		return (write(2, "Error: Unclosed Quotes\n", 24), NULL);
	res = ft_strdup("");
	line_where = 0;
	if (!line)
		return (free(res), NULL);
	while (line[line_where])
	{
		res = ft_str_append(res, ft_expander_nxt(line, &line_where, env, data));
		if (!res)
		{
			write(2, "Malloc: Error\n", 15);
			return (NULL);
		}
		if (ft_is_space_or_tab(line[line_where]))
		{
			while (ft_is_space_or_tab(line[line_where]))
				line_where++;
			res = ft_str_append(res, ft_strdup(" "));
		}
	}
	return (res);
}
