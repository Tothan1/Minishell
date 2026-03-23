/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:33:34 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/03/23 14:46:47 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

typedef struct	s_input {
	char		*command;
	char		**options;
	int		input;
	int		output;
	t_input	*next;
	t_input	*prev;
}	t_input;

#endif


//test.txt < ls | wc -w > test.txt
//access(path, option ) pour determiner si c est un fichier ou commande
//t_input[0]		t_input[1]

ls > test.txt