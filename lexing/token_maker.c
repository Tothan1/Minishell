/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_maker.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 16:23:26 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/30 16:58:49 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexxing.h"
#include "../include/minishell.h"

t_token	*ft_token_make_pipe(t_token *token)
{
	token->type = PIPE;
	token->value = malloc(2);
	if (!token->value)
		return (NULL);
	token->value = "|\0";
	return (token);
}

t_token	*ft_token_make_redir_in(t_token *token)
{
	token->type = REDIR_IN;
	token->value = malloc(2);
	if (!token->value)
		return (NULL);
	token->value = "<\0";
	return (token);
}

t_token	*ft_token_make_redir_out(t_token *token)
{
	token->type = REDIR_OUT;
	token->value = malloc(2);
	if (!token->value)
		return (NULL);
	token->value = ">\0";
	return (token);
}

t_token	*ft_token_make_append(t_token *token)
{
	token->type = APPEND;
	token->value = malloc(3);
	if (!token->value)
		return (NULL);
	token->value = ">>\0";
	return (token);
}

t_token	*ft_token_make_heredoc(t_token *token)
{
	token->type = HEREDOC;
	token->value = malloc(3);
	if (!token->value)
		return (NULL);
	token->value = "<<\0";
	return (token);
}
