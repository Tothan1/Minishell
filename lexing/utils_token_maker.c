/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_maker.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 16:23:26 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/31 21:00:14 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexxing.h"
#include "../include/minishell.h"

t_token	*ft_token_make_pipe(t_token *token)
{
	token->type = PIPE;
	token->value = ft_strdup("|\0");
	if (!token->value)
		return (NULL);
	return (token);
}

t_token	*ft_token_make_redir_in(t_token *token)
{
	token->type = REDIR_IN;
	token->value = ft_strdup("<\0");
	if (!token->value)
		return (NULL);
	return (token);
}

t_token	*ft_token_make_redir_out(t_token *token)
{
	token->type = REDIR_OUT;
	token->value = ft_strdup(">\0");
	if (!token->value)
		return (NULL);
	return (token);
}

t_token	*ft_token_make_append(t_token *token)
{
	token->type = APPEND;
	token->value = ft_strdup(">>\0");
	if (!token->value)
		return (NULL);
	return (token);
}

t_token	*ft_token_make_heredoc(t_token *token)
{
	token->type = HEREDOC;
	token->value = ft_strdup("<<\0");
	if (!token->value)
		return (NULL);
	return (token);
}
