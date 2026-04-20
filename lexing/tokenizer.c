/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 22:20:35 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/20 16:08:49 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

//cherche la fin de guillemet
//strjoin depuis la derniere expansion jusqu a la ou on est + decaler line_where jusqua apres le $...
//char valid dans le nom : lettres (maj et min), chiffres, underscore
static char	*ft_extract_quoted(char *line, int *line_where)
{
	char	*content;
	int		start;

	(*line_where)++;
	start = *line_where;
	content = NULL;
	while (line[*line_where] && line[*line_where] != line[start - 1])
		(*line_where)++;
	content = ft_substr(line, start, (*line_where) - start);
	(*line_where)++;
	return (content);
}

// avance i jusqu'au prochain espace/quote/redirect, retourne la valeur expanded
static char	*ft_extract_word(char *line, int *line_where)
{
	char	*content;
	int		start;

	content = NULL;
	start = *line_where;
	if (line[start] != '$')
	{
		while (line[*line_where] && !ft_is_space_or_tab(line[*line_where]) && !ft_is_redirect(line[*line_where]) && !ft_is_quotes(line[*line_where]))
			(*line_where)++;
		content = ft_substr(line, start, *line_where - start);
	}
	return (content);
}

//set a redirect in a t_token
// type is set in the sub functions
t_token	*ft_put_redirect(char *line, int *line_where)
{
	t_token	*token;
	int		i;

	i = 0;
	token = ft_new_t_token();
	if (!token)
		return (NULL);
	(*line_where) += ft_skip_redirect(line);
	if (line[i] == '|')
		return (ft_token_make_pipe(token));
	else if (line[i] == '<')
	{
		if (line[i + 1] == '<')
			return (ft_token_make_heredoc(token));
		return (ft_token_make_redir_in(token));
	}
	else if (line[i] == '>')
	{
		if (line[i + 1] == '>')
			return (ft_token_make_append(token));
		return (ft_token_make_redir_out(token));
	}
	return (NULL);
}

//NEW ONE
t_token	*ft_put_token(char *line, int *line_where, t_env *env )
{
	t_token	*token;
	char	*segment;
	char	*tmp;
	int		i;

	(void)env;
	token = ft_new_t_token();
	if (!token)
		return (NULL);
	token->value = ft_strdup("");
	token->type = WORD;
	i = 0;
	segment = NULL;
	while (line[i] && !ft_is_space_or_tab(line[i]) && !ft_is_redirect(line[i]))
	{
		if (ft_is_quotes(line[i]))
			segment = ft_extract_quoted(line, &i);
		else
			segment = ft_extract_word(line, &i);
		if (!segment)
		{
			free(token->value);
			free(token);
			return (NULL);
		}
		tmp = ft_strjoin(token->value, segment);
		free(token->value);
		free(segment);
		token->value = tmp;
	}
	*line_where += i;
	return (token);
}
