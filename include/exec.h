/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:31:58 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/03/24 17:31:59 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



# include "struct.h" 

/*EXEC*/
void	error_command(char *msg_error, int nb_exit);
void	redirection(t_command input, char **envp);
