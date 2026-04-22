/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_helper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/20 15:27:52 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/20 16:46:42 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

t_input	*cmdhlp_pipe(t_input *cmd)
{
	cmd->next = ft_new_t_input();
	if (!cmd->next)
		return (NULL);
	cmd->next->prev = cmd;
	return (cmd->next);
}
