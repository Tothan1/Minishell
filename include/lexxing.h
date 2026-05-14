/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 19:45:56 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/14 22:22:57 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*#ifndef LEXXING_H
#define LEXXING_H

#include "../include/minishell.h"
#include <string.h>

*/
/*
typedef enum e_redir{
	WORD,
	PIPE,
	REDIR_IN,
	REDIR_OUT,
	HEREDOC,
	APPEND,
	S_QUOTE,
	D_QUOTE,
}	t_redir;*/

/*struct input
typedef struct	s_input {
	char			**options;
	char			*input;
	char			*output;
	t_redir			type;
	struct s_input	*next;
	struct s_input	*prev;
}	t_input;*/

// struct des tokens
typedef struct s_token
{
	t_redir			type;
	char			*value;
	struct s_token	*next;
}					t_token;

// MAIN FUNCTION
int		main_lexxing(char *line, t_data *data);

// EXPANDER
char	*ft_expander_main(char *line, t_env *env, t_data *data);
char	*ft_strcpy_d_quote(char *s);
char	*ft_expander(char *to_find, t_env *first, int *line_where);
char	*ft_expand_quoted(char *line, int *line_where, int exp, t_data *data);
char	*ft_heredoc_expd(char *line, int *lw);
char	*ft_worder(char *line, int *line_where);
char	*ft_expander_nxt(char *line, int *lw, t_env *env, t_data *data);
char	*ft_expander_nxt_if_dollar(char *line, int *lw,
			t_env *env, t_data *data);

// smaller function
int		ft_is_redirect(char c);
int		ft_is_space_or_tab(char c);
int		ft_is_quotes(char c);
int		ft_is_d_quotes(char c);
int		ft_is_s_quotes(char c);
int		ft_is_type_io(t_redir i);

// token_maker
t_token	*ft_token_make_pipe(t_token *token);
t_token	*ft_token_make_redir_out(t_token *token);
t_token	*ft_token_make_redir_in(t_token *token);
t_token	*ft_token_make_append(t_token *token);
t_token	*ft_token_make_heredoc(t_token *token);

// checker
int		ft_lexx_checker(t_token *first);

// skippers
int		ft_skip_redirect(char *line);
int		ft_skip_word(char *line);
int		ft_skip_space(char *line);
int		ft_skip_to_next_quote(char *line);

// uncategorized
int		ft_len_finder(char *line);

// CLEANER
void	ft_free_t_input(t_input *cmd);
int		ft_token_list_cleaner(t_token *first);
void	*ft_free_one_token(t_token *token);

// tokenizer
t_token	*ft_put_token(char *line, int *line_where);
t_token	*ft_put_redirect(char *line, int *line_where);
t_token	*ft_put_quotes(char *line, int *line_where);

// command maker
t_input	*ft_put_in_command(t_token *first);
int		ft_is_type_redir(t_token *first);

// struct maker
t_input	*ft_new_t_input(void);
t_token	*ft_new_t_token(void);
t_env	*ft_new_t_env(void);

// LIBFT
char	*ft_substr(char const *s, unsigned int start, size_t len);
size_t	ft_strlen(const char *s);
char	*ft_strdup(const char *s);
char	*ft_strdup(const char *s);

// test.c
int		print_test(t_token *first);
int		print_test2(t_input *first);

//cmd helper
int		ft_fd_creat(char *output);
char	**ez_init(char *value);
void	ft_free_if_io(t_input *cmd, t_redir i);
t_input	*cmdhlp_pipe(t_input *cmd);
char	*exphlp_quoted(char *line, int *line_where, char *content,
			t_data *data);
char	*exphlp_quoted_nodollar(char *line, int *line_where, char *content);
int		ft_is_valid_name_char(char c);
int		ft_var_name_len(char *line);
char	*ft_str_append(char *s1, char *s2);

int		ft_var_name_len(char *line);
char	*ft_str_append(char *s1, char *s2);
//#endif