/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 19:45:56 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/24 17:06:44 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXXING_H
# define LEXXING_H

typedef enum e_redir{
	WORD,
	PIPE,
	REDIR_IN,
	REDIR_OUT,
	HEREDOC,
	APPEND,
	S_QUOTE,
	D_QUOTE,
}	t_redir;

typedef struct s_token{
	t_redir			type;
	char			*value;
	struct s_token	*next;
}	t_token;

int		ft_is_separator(char *c);
int		is_space_or_tab(char *c);

#endif