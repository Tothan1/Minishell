/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:31:58 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/14 22:13:16 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "struct.h"

/*UTILS*/
int		command_parent(t_data *data);
void	ft_close(t_data *data, int input, int ouput);
void	error_input_or_output(t_data *data, int input, int output);
void	error_status(t_data *data, int len_command);
void	ft_one_fd_close(int *fd);
/*SIGNAL*/
void	set_signal_action(int signal);

/*PARSING EXIT AND UNSET*/
int		event_not_found(char **verif, int j, t_data *data);
int		invalid_option(char **verif, int j, t_data *data, char *command);
int		parsing_export(char **verif, int j, t_data *data);

/*PARSING*/
void	parsing_exit(t_input *input, t_data *data);

/*ENV*/
char	**env_empty(void);
void	build_or_add_env(char **envp, t_env **env, t_data *data);
t_env	*find_in_env(t_env *env, char *to_find);

/*EXEC*/
int		msg_error(char *command, char *error);
void	error_command(char *command, char *error, int nb_exit);
void	error_exec(char *msg, int status, t_data *data);
void	redirection(t_data *data);
void	redirection_in_child_process(t_data *data);
void	command_in_env(t_input *command, t_env *env, t_data *data);
void	manage_input_and_output(t_data *data, int *pipefd, int len_command);
void	start_exec(t_data *data, int len_command);

/*built_in_commands*/
void	print_env(t_env *env);
void	command_echo(t_input *input, char **print, t_data *data);
void	command_cd(char *path, t_data *data);
void	remove_env(t_data *data, t_env **env, char **to_remove);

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
void	main_here_doc(t_data *data, char **delimiter, int *pipefd);
void	exec_here_doc(t_data *data, char *all_input_user, int *pipefd);
char	*expender_here_doc(t_env *env, char *str, int i);
void	disable_echoctl(void);
int		is_delimiter(char *last_input_user, char *delimiter);
