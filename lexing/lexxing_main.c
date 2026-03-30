/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing_main.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 17:56:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/30 18:11:48 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "lexxing.h"

//set a redirect in a t_token
t_token	*ft_put_redirect(char *line)
{
	t_token	*token;
	int		i;

	i = 0;
	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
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

//will put in token a litteral char *
t_token	*ft_put_token(char *line)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	token->value = ft_substr(line, 0, ft_len_finder(line));
	if (!token->value)
		return (NULL);
	token->type = WORD;
	return (token);
}

int	ft_skip_redirect(char *line)
{
	if (line[0] == '|')
		return (1);
	else if (line[0] == '<')
	{
		if (line[1] == '<')
			return (2);
		return (1);
	}
	else if (line[0] == '>')
	{
		if (line[1] == '>')
			return (2);
		return (1);
	}
	return (0);
}

int	ft_skip_word(char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (0);
	while (line[i] && !ft_is_space_or_tab(line[i]) && !ft_is_redirect(line[i]))
		i++;
	return (i);
}

//tell where is next token by incrementing while it s space or tab
int	ft_skip_space(char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (0);
	while (line[i] && ft_is_space_or_tab(line[i]))
		i++;
	return (i);
}

//fonction controle principale du lexxing
// < > << >> |
//free tous les tokens ici en cas d erreur malloc a la ligne if (!tmp) gere toute les erreurs en vrai
int	main_lexxing(char *line)
{
	t_token	*first;
	t_token	*next;
	t_token	*prev;
	int		i;

	i = 0;
	first = NULL;
	prev = NULL;
	while (line[i])
	{
		i += ft_skip_space(&line[i]);
		if (!line[i])
			break ;
		if (ft_is_redirect(line[i]) == 1)
		{
			next = ft_put_redirect(&line[i]);
			i += ft_skip_redirect(&line[i]);
		}
		else
		{
			next = ft_put_token(&line[i]);
			i += ft_skip_word(&line[i]);
		}
		if (!next)
			return (1);
		if (!first)
			first = next;
		if (prev)
			prev->next = next;
		prev = next;
	}
	printf("%d\n", i);
	next = NULL;
	print_test(first);
	return (0);
}
