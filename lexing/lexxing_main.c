/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing_main.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 17:56:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/05/14 18:49:20 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

// new one
static t_token	*ft_make_token_list(int i, t_token *first, char *line)
{
	t_token	*next;
	t_token	*prev;

	prev = NULL;
	while (line[i])
	{
		i += ft_skip_space(&line[i]);
		if (!line[i])
			break ;
		if (ft_is_redirect(line[i]))
			next = ft_put_redirect(&line[i], &i);
		else
			next = ft_put_token(&line[i], &i);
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

char	*ft_expander_main(char *line, t_env *env, t_data *data)
{
	int		line_where;
	char	*res;

	if (!ft_quote_check(line))
		return (write(2, "Minishell: Error: Unclosed Quotes\n", 35), NULL);
	res = ft_strdup("");
	line_where = 0;
	if (!line)
		return (free(res), NULL);
	while (line[line_where])
	{
		res = ft_str_append(res, ft_expander_nxt(line, &line_where, env, data));
		if (!res)
		{
			write(2, "Malloc: Error\n", 15);
			return (NULL);
		}
		if (ft_is_space_or_tab(line[line_where]))
		{
			while (ft_is_space_or_tab(line[line_where]))
				line_where++;
			res = ft_str_append(res, ft_strdup(" "));
		}
	}
	return (res);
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

	expanded = ft_expander_main(line, data->env, data);
	if (!expanded)
		return (1);
	first = ft_make_token_list(0, NULL, expanded);
	free(expanded);
	if (!first)
		return (1);
	if (ft_lexx_checker(first))
		return (data->error_status = 2, ft_token_list_cleaner(first), 1);
	command = ft_put_in_command(first);
	if (!command)
		return (ft_putstr_fd("Malloc error\n", 2), 1);
	ft_token_list_cleaner(first);
	data->first = command;
	data->current = command;
	start_exec(data, lstsize_for_t_input(data->current));
	ft_free_t_input(data->first);
	data->first = NULL;
	return (0);
}
