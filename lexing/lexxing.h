/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 19:45:56 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/30 17:12:16 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXXING_H
# define LEXXING_H

# include <string.h>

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

//MAIN FUNCTION
int		main_lexxing(char *line);

//smaller function
int		ft_is_redirect(char c);
int		ft_is_space_or_tab(char c);
int		ft_len_finder(char *line);

//token_maker
t_token	*ft_token_make_pipe(t_token *token);
t_token	*ft_token_make_redir_out(t_token *token);
t_token	*ft_token_make_redir_in(t_token *token);
t_token	*ft_token_make_append(t_token *token);
t_token	*ft_token_make_heredoc(t_token *token);

//LIBFT
char	*ft_substr(char const *s, unsigned int start, size_t len);
size_t	ft_strlen(const char *s);
char	*ft_strdup(const char *s);

//test.c
void	print_test(t_token *first);

#endif