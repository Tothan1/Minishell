/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:31:58 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/10 04:10:51 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "struct.h"

/*UTILS*/
int		command_parent(t_data *data);
void	ft_close(t_data *data, int input, int ouput);

/*SIGNAL*/
void	set_signal_action(int signal);

int		parsing_export(char **verif, int j, t_data *data);
void	parsing_exit(t_input *input, t_data *data);
/*ENV*/
char	**env_empty(void);
void	build_or_add_env(char **envp, t_env **env, t_data *data);
t_env	*find_in_env(t_env *env, char *to_find);

/*EXEC*/
void	msg_error(char *command, char *error);
void	error_command(char *command, char *error, int nb_exit);
void	error_exec(char *msg, int status, t_data *data);
void	redirection(t_data *data);
void	redirection_in_child_process(t_data *data);
void	command_in_env(t_input *command, t_env *env, t_data *data);
void	child_process(t_data *data, int *pipefd, int nb_c, int len_c);
void	start_exec(t_data *data, int len_command);

/*built_in_commands*/
void	print_env(t_env *env);
void	command_echo(t_input *input, char **print, t_data *data);
void	command_cd(char *path, t_data *data);
void	remove_env(t_env **env, char **to_remove);

/*LISTE UTILS*/
t_env	*lstnew(char *title, char *content, int index);
void	lstadd_front(t_env **lst, t_env *new, t_env *previous);
void	lstadd_back(t_env **lst, t_env *new);
void	lstadd_back_for_t_input(t_input **lst, t_input *new);
int		lstsize(t_env *lst);
int		lstsize_for_t_input(t_input *lst);
t_env	*lstlast(t_env *lst);
t_env	*lstfirst(t_env *lst);

/*HERE_DOC*/
void	main_here_doc(t_data *data, char **delimiter, int *pipefd,
			int nb_command);
int		ft_if_expender(t_env *env, char *to_check);
int		is_delimiter(char *last_input_user, char *delimiter);
void	disable_echoctl(void);
