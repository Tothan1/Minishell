/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   constructer.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 19:11:24 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/02 15:22:07 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

//typedef struct s_input
//{
//	char			**options;
//	char			*input;
//	t_redir			type_input;
//	char			*output;
//	t_redir			type_output;
//	struct s_input	*next;
//	struct s_input	*prev;
//	char			**delimiter;
//	t_redir			type;
//}					t_input;
t_input	*ft_new_t_input(void)
{
	t_input	*cmd;

	cmd = malloc(sizeof(t_input));
	if (!cmd)
		return (NULL);
	cmd->options = NULL;
	cmd->next = NULL;
	cmd->prev = NULL;
	cmd->type = NONE;
	cmd->input = NULL;
	cmd->output = NULL;
	cmd->type_input = NONE;
	cmd->type_input = NONE;
	cmd->delimiter = NULL;
	return (cmd);
}

//typedef struct s_env
//{
//	int				index;
//	char			*title;
//	char			*content;
//	struct s_env	*next;
//	struct s_env	*previous;
//}					t_env;
t_env	*ft_new_t_env(void)
{
	t_env	*env;

	env = malloc(sizeof(t_data));
	if (!env)
		return (NULL);
	env->index = -1;
	env->title = NULL;
	env->content = NULL;
	env->next = NULL;
	env->previous = NULL;
	return (env);
}

//typedef struct s_token{
//	t_redir			type;
//	char			*value;
//	struct s_token	*next;
//}	t_token;
t_token	*ft_new_t_token(void)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	token->value = NULL;
	token->next = NULL;
	return (token);
}
