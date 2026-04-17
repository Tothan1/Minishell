/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexxing_main.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 17:56:55 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/17 12:06:20 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/* OLD ONE
t_token	*ft_make_token_list(int i, t_token *first, t_token *prev, char *line)
{
	t_token	*next;

	while (line[i])
	{
		i += ft_skip_space(&line[i]);
		if (!line[i])
			break ;
		if (ft_is_redirect(line[i]) == 1)
			next = ft_put_redirect(&line[i], &i);
		else if (ft_is_quotes(line[i]) == 1)
			next = ft_put_quotes(&line[i], &i);
		else
			next = ft_put_token(&line[i], &i);
		if (!next)
			return (NULL);
		if (!first)
			first = next;
		if (prev)
			prev->next = next;
		prev = next;
		printf("%s -%d| ", next->value, next->type);
	}
	printf("\n");
	return (first);
}
*/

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
			return (NULL); // free t_token ici + faire un retour d erreur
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
	int		i;
	char	*expanded;
	t_token	*test;

	i = 0;
	first = NULL;
	expanded = ft_expander_main(line, data->env);
	// free(line);
	first = ft_make_token_list(i, first, expanded, data);
	test = first;
	while (test)
	{
		//printf("contetn -> %s\n", test->value);
		test = test->next;
	}
	if (!first)
		return (1);
	if (ft_lexx_checker(first))
		return (1);
	command = ft_put_in_command(first);
	ft_token_list_cleaner(first);
	data->first = command;
	data->current = command;
	start_exec(data, lstsize_for_t_input(data->current));
	return (0);
}
