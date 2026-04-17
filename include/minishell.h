/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:08:27 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/17 12:04:34 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

/*LIBRARIES*/
# include "../libft/libft.h"
# include "exec.h"
# include "lexxing.h"
# include <stdio.h>
# include "struct.h"
# include <fcntl.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdlib.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>
/*FUNCTIONS*/

// in exit.c
void	ft_exit(int status, char *line, t_env *env);

#endif
