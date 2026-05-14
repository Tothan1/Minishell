/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_helper.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 15:08:49 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/14 18:29:19 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static char	*shortener(char *to_free, char *content, t_env *truc)
{
	free(to_free);
	to_free = content;
	content = ft_strjoin(content, truc->content);
	free(to_free);
	return (content);
}

char	*exphlp_quoted(char *line, int *lw, char *content, t_data *data)
{
	char	*to_free;
	t_env	*truc;

	(*lw)++;
	if (line[*lw] == '?')
	{
		(*lw)++;
		return (ft_str_append(content, ft_itoa(data->old_error_status)));
	}
	if (!ft_is_valid_name_char(line[*lw]))
		return (ft_str_append(content, ft_strdup("$")));
	to_free = ft_substr(line, (*lw), ft_var_name_len(&line[*lw]));
	truc = find_in_env(data->env, to_free);
	if (!truc)
		truc = ft_new_t_env();
	if (!truc)
		return (NULL);
	content = shortener(to_free, content, truc);
	if (!content)
		return (NULL);
	if (truc->index == -1)
		free(truc);
	(*lw) += ft_var_name_len(&line[*lw]);
	return (content);
}

char	*exphlp_quoted_nodollar(char *line, int *line_where, char *content)
{
	char	*to_free;
	char	*tmp;

	to_free = ft_substr(line, *line_where, 1);
	if (!to_free)
		return (free(content), NULL);
	tmp = content;
	content = ft_strjoin(content, to_free);
	free(tmp);
	if (!content)
		return (free(to_free), free(content), NULL);
	free(to_free);
	(*line_where)++;
	return (content);
}
