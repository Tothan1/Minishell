/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing_main.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 17:56:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/20 19:42:44 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

// new one
t_token	*ft_make_token_list(int i, t_token *first, char *line, t_data *data)
{
	t_token	*next;
	t_token	*prev;
	t_env	*first_env;

	first_env = data->env;
	prev = NULL;
	while (line[i])
	{
		i += ft_skip_space(&line[i]);
		if (!line[i])
			break ;
		if (ft_is_redirect(line[i]))
			next = ft_put_redirect(&line[i], &i);
		else
			next = ft_put_token(&line[i], &i, first_env);
		if (!first)
			first = next;
		if (!next)
			return (NULL);
		if (prev)
			prev->next = next;
		prev = next;
	}
	return (first);
}

// fonction controle principale du lexxing
// < > << >> |
// free tous les tokens ici en cas d erreur malloc a la ligne if (!tmp)
// gere toute les erreurs en vrai
// erreur gerer sur le return (1);
int	main_lexxing(char *line, t_data *data)
{
	t_token	*first;
	t_input	*command;
	char	*expanded;

	first = NULL;
	expanded = ft_expander_main(line, data->env, data);
	first = ft_make_token_list(0, first, expanded, data);
	free(expanded);
	if (!first)
		return (1);
	if (ft_lexx_checker(first))
	{
		data->error_status = 2;
		return (ft_token_list_cleaner(first), 1);
	}
	command = ft_put_in_command(first);
	if (!command)
		return (ft_putstr_fd("Malloc error\n", 2), 1);
	ft_token_list_cleaner(first);
	data->first = command;
	data->current = command;
	start_exec(data, lstsize_for_t_input(data->current));
	ft_free_t_input(command);
	return (0);
}
