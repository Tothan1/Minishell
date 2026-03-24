/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 19:45:56 by lverschu          #+#    #+#             */
/*   Updated: 2026/03/24 11:58:33 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXXING_H
# define LEXXING_H

//faire une valise pour toute les valeurs utiles au lexxing
typedef struct	s_lex_data{
	int		*redirect;
	int		redirect_count;
}	t_lex_data;

#endif