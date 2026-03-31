/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:31:58 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/03/31 16:56:30 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



# include "struct.h" 

/*ENV*/
void	build_env(char **envp, t_env **env);

/*EXEC*/
void	error_command(char *msg_error, int nb_exit);
void	redirection(t_command input, char **envp);

/*built_in_commands*/
void	print_env(t_env *env);
void	add_env(t_env *env, char **options);
void	command_echo(t_command *command, char **print);
void	command_cd(char *path);
void	add_env(t_env *env, char **options);
void	remove_env(t_env **env, char *to_remove);

/*LISTE UTILS*/
t_env	*lstnew(char *title, char * content, int index);
void	lstadd_front(t_env **lst, t_env *new, t_env *previous);
void	lstadd_back(t_env **lst, t_env *new);
int	lstsize(t_env *lst);
