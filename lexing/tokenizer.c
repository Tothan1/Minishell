/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 22:20:35 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/02 21:19:31 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "lexxing.h"

//line_where c est le i de quand on appelle la fonction, en gros c est la ou on
//en est vraiment quoi :} dans la fonction qui appellen en somme
//va tokenizer (womanizer aah (la chanson la`)) des que y a des quotes
t_token	*ft_put_quotes(char *line, int *line_where)
{
	t_token	*token;
	int		j;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	(*line_where) += ft_skip_to_next_quote(line);
	token->next = NULL;
	j = ft_skip_to_next_quote(line);
	if (!j)
		return (NULL);
	if (ft_is_s_quotes(line[0]))
		token->type = S_QUOTE;
	else if (ft_is_d_quotes(line[0]))
		token->type = D_QUOTE;
	token->value = ft_substr(line, 1, j - 2);
	//printf ("put quotes done = %s\n", token->value);
	return (token);
}

//set a redirect in a t_token
// type is set in the sub functions
t_token	*ft_put_redirect(char *line, int *line_where)
{
	t_token	*token;
	int		i;

	i = 0;
	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	token->next = NULL;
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

//will put in token a char *
t_token	*ft_put_token(char *line, int *line_where)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	(*line_where) += ft_skip_word(line);
	token->value = ft_substr(line, 0, ft_len_finder(line));
	if (!token->value)
		return (NULL);
	token->type = WORD;
	token->next = NULL;
	return (token);
}