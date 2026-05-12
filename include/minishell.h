/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:08:27 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/12 16:24:51 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

/*LIBRARIES*/
# include "../libft/libft.h"
# include "exec.h"
# include <sys/stat.h>
# include "lexxing.h"
# include "struct.h"
# include <fcntl.h>
# include <termios.h>
# include <limits.h>
# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <stdlib.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>
/*FUNCTIONS*/
extern int		g_status;

// in exit.c
void	ft_exit(long status, char *line, t_data *data, char *error);
void	free_env(t_env *env);
void	free_all(t_data *data, char *first);
void	ft_nothing(int ac, char **av);
int		ft_quote_check(char *line);

#endif