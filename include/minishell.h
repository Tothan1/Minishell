/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:08:27 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/15 19:25:15 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H


/*LIBRARIES*/
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <signal.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <limits.h>

# include "exec.h"
# include "lexxing.h"
# include "struct.h" 
# include "../libft/libft.h" 
/*FUNCTIONS*/

//in exit.c
void	ft_exit (int status, char *line,  t_env	*env);

#endif
