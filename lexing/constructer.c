/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   constructer.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 19:11:24 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/13 13:25:11 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

//typedef struct	s_input {
//	char			**options;
//	char			 *input;
//	char			*output;
//	struct s_input	*next;
//	struct s_input	*prev;
//}	t_input;
t_input	*ft_new_t_input()
{
	t_input *cmd;

	cmd = malloc(sizeof(t_input));
	if (!cmd)
		return (NULL);
	cmd->options = NULL;
	cmd->next = NULL;
	cmd->prev = NULL;
	cmd->type = NONE;
	cmd->input = NULL;
	cmd->output = NULL;
	return (cmd);
}

//typedef struct s_token{
//	t_redir			type;
//	char			*value;
//	struct s_token	*next;
//}	t_token;
t_token	*ft_new_t_token()
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	if (!token->value)
		return (NULL);
	token->next = NULL;
	token->value = ft_strdup("");
	return (token);
}
