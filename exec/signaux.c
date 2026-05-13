/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signaux.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 15:50:39 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/12 16:16:17 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	sigint_handler(int signal)
{
	int	status;

	status = 0;
	if (signal == SIGINT)
		status = 130;
	if (g_status == 0)
	{
		printf("\n");
		g_status = status;
		return ;
	}
	if (g_status != 3)
	{
		printf("\n");
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
	}
	g_status = status;
}

void	sigint_handler_here_doc(int signal)
{
	if (signal == SIGINT)
	{
		printf("^C\n");
		g_status = 130;
	}
}

void	set_signal_action(int signal)
{
	struct sigaction	act;
	struct sigaction	act_sigint;

	ft_memset(&act, 0, sizeof(act));
	ft_memset(&act_sigint, 0, sizeof(act_sigint));
	if (signal == 3)
		g_status = 3;
	if (signal == 2 || signal == 0 || signal == 3)
		act.sa_handler = SIG_IGN;
	else
		act.sa_handler = SIG_DFL;
	if (signal == 2)
		act_sigint.sa_handler = sigint_handler_here_doc;
	else
		act_sigint.sa_handler = sigint_handler;
	sigaction(SIGQUIT, &act, NULL);
	sigaction(SIGINT, &act_sigint, NULL);
}
