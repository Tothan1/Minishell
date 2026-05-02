/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_what_is_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/02 14:40:13 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/02 14:41:27 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	ft_is_type_io(t_redir i)
{
	if (i == APPEND || i == REDIR_OUT || i == REDIR_IN || i == HEREDOC)
		return (1);
	return (0);
}
