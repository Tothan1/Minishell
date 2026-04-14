/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 22:20:35 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/14 19:51:39 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

//line_where c est le i de quand on appelle la fonction, en gros c est la ou on
//en est vraiment quoi :} dans la fonction qui appellen en somme
//va tokenizer (womanizer aah (la chanson la`)) des que y a des quotes
/*t_token	*ft_put_quotes(char *line, int *line_where)
{
	t_token	*token;
	int		j;

	token = ft_new_t_token();
	if (!token)
		return (NULL);
	j = ft_skip_to_next_quote(line) + 1;
	if (!j)
		return (NULL);
	if (ft_is_s_quotes(line[0]))
		token->type = S_QUOTE;
	else if (ft_is_d_quotes(line[0]))
		token->type = D_QUOTE;
	token->value = ft_substr(line, 1, j - 2);
	(*line_where) += j;
	return (token);
}*/
/*
char	*ft_getenv(char *name, t_env *env)
{
	t_env	*curr;

	curr = env;
	while (curr)
	{
		if (ft_strncmp(curr->Title, name, ft_strlen(name)) == 0 && ft_strlen(curr->Title) == ft_strlen(name))
			return (curr->content);
		curr = curr->next;
	}
	return (NULL);
}

static char	*ft_extract_var_name(char *str, int *i)
{
	int	start;

	start = *i;
	while (str[*i] && (ft_isalnum(str[*i]) || str[*i] == '_'))
		(*i)++;
	return (ft_substr(str, start, *i - start));
}

char	*ft_expand_var(char *str, t_env *env)
{
	char	*result;
	char	*var_name;
	char	*var_val;
	char	*tmp;
	char	buf[2];
	int		i;

	result = ft_strdup("");
	i = 0;
	while (str[i])
	{
		if (str[i] == '$' && str[i + 1] && str[i + 1] != ' ')
		{
			i++;
			var_name = ft_extract_var_name(str, &i);
			var_val = ft_getenv(var_name, env); // cherche dans env
			free(var_name);
			tmp = ft_strjoin(result, var_val ? var_val : "");
			free(result);
			result = tmp;
		}
		else
		{
			buf[0] = str[i];
			buf[1] = '\0';
			tmp = ft_strjoin(result, buf);
			free(result);
			result = tmp;
			i++;
		}
	}
	return (result);
}
*/

//reprendre find_in_env dans env.c
static char	*ft_expander(char *to_find, t_env *first)
{
	char	*res;
	t_env	*curr;

	res = NULL;
	curr = first;
	printf("to find === %s\n", to_find);
	while (curr)
	{
		if (ft_strncmp(curr->Title, to_find, ft_strlen(curr->Title)) == 0)
		{
			res = ft_strdup(curr->content);
			break ;
		}	
		curr = curr->next;
	}
	return (res);
}

//cherche la fin de guillemet
//strjoin depuis la derniere expansion jusqu a la ou on est + decaler line_where jusqua apres le $...
static char	*ft_extract_quoted(char *line, int *line_where, int expand, t_env *env)
{
	char	*content;
	char	*result;
	int		start;

	(*line_where)++;
	result = NULL;
	start = *line_where;
	while (line[*line_where] && line[*line_where] != line[start - 1])
	{
		if (expand && line[*line_where] == '$')
		{
			if (!result)
				result = ft_strjoin(ft_strdup(""), ft_substr(line, start, line_where - start));
			else
				result = ft_strjoin();
		}
		(*line_where)++;
	}
	return (content);
}

// avance i jusqu'au prochain espace/quote/redirect, retourne la valeur expanded
static char	*ft_extract_word(char *line, int *line_where, t_env *env)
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
	else if (line[*line_where] == '$')
	{
		(*line_where)++;
		start++; //skip le dalleur (amuhrikeune feuk yeauuuhr)
		while (line[*line_where] && !ft_is_space_or_tab(line[*line_where]) && !ft_is_redirect(line[*line_where]) && !ft_is_quotes(line[*line_where]))
		{
			(*line_where)++;
			if (line[*line_where] == '$')
				break;
		}
		if ((*line_where - start) == 0)
			return (ft_strdup(""));
		content = ft_expander(ft_substr(line, start, *line_where - start), env);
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
t_token *ft_put_token(char *line, int *line_where, t_env *env)
{
	t_token	*token;
	char	*segment;
	char	*tmp;
	int		i;
	
	token = ft_new_t_token();
	if (!token)
		return (NULL);
	token->value = ft_strdup("");
	token->type = WORD;
	i = 0;
	while (line[i] && !ft_is_space_or_tab(line[i]) && !ft_is_redirect(line[i]))
	{
		if (ft_is_d_quotes(line[i]))
			segment = ft_extract_quoted(line, &i, 1, env);
		else if (ft_is_s_quotes(line[i]))
			segment = ft_extract_quoted(line, &i, 0, env);
		else
			segment = ft_extract_word(line, &i, env);
		printf("i = %d le char = %c, le segment = %s\n", i, line[i], segment);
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

//PROBLEME ICI CA SKIP MAL LES MOTS AVEC LES QUOTES
//will put in token a char *
/*OLD ONE
t_token	*ft_put_token(char *line, int *line_where)
{
	t_token	*token;

	token = ft_new_t_token();
	if (!token)
		return (NULL);
	(*line_where) += ft_skip_word(line);
	token->value = ft_substr(line, 0, ft_len_finder(line));
	if (!token->value)
		return (NULL);
	token->type = WORD;
	return (token);
}
*/