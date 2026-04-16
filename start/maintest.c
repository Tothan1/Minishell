/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   maintest.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:04:03 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/16 16:24:44 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/* t_input	*initialise_test_here_doc(t_input *command, t_data *data,
		t_env *env)
{
	t_input	*newlst;

	newlst = malloc(sizeof(t_input));
	// if (!newlst)
	// return (NULL);
	newlst->options = (char **)malloc(sizeof(char *) * (3));
	newlst->options[0] = ft_strdup("wc");
	newlst->options[1] = "-w";
	newlst->options[2] = NULL;
	newlst->type_input = HEREDOC;
	newlst->input = "EOF";
	newlst->output = NULL;
	data->env = env;
	newlst->next = NULL;
	newlst->prev = NULL;
	lstadd_back_for_t_input(&command, newlst);
	return (command);
}

t_input	*initialise_test(t_input *command, t_data *data, t_env *env)
{
	t_input	*newlst;

	newlst = malloc(sizeof(t_input));
	// if (!newlst)
	// return (NULL);
	newlst->options = (char **)malloc(sizeof(char *) * (3));
	newlst->options[0] = ft_strdup("wc");
	newlst->options[1] = "-w";
	newlst->options[2] = NULL;
	newlst->type_input = NONE;
	newlst->input = NULL;
	newlst->output = NULL;
	data->env = env;
	newlst->next = NULL;
	newlst->prev = NULL;
	lstadd_back_for_t_input(&command, newlst);
	return (command);
}

t_input	*initialise_test2(t_input *command, t_data *data, t_env *env)
{
	t_input	*newlst;

	newlst = malloc(sizeof(t_input));
	// if (!newlst)
	// return (NULL);
	newlst->options = (char **)malloc(sizeof(char *) * (2));
	newlst->options[0] = ft_strdup("ls");
	// newlst->options[1] = "-a";
	newlst->options[1] = NULL;
	newlst->input = NULL;
	newlst->type_input = NONE;
	newlst->output = NULL;
	data->env = env;
	newlst->next = NULL;
	newlst->prev = NULL;
	lstadd_back_for_t_input(&command, newlst);
	return (command);
}
t_input	*initialise_test3(t_input *command, t_data *data, t_env *env)
{
	t_input	*newlst;

	newlst = malloc(sizeof(t_input));
	// if (!newlst)
	// return (NULL);
	newlst->options = (char **)malloc(sizeof(char *) * (3));
	newlst->options[0] = ft_strdup("wc");
	newlst->options[1] = NULL;
	newlst->input = NULL;
	newlst->output = NULL;
	data->env = env;
	newlst->prev = NULL;
	newlst->next = NULL;
	lstadd_back_for_t_input(&command, newlst);
	return (command);
}
t_input	*initialise_test4(t_input *command, t_data *data, t_env *env)
{
	t_input	*newlst;

	newlst = malloc(sizeof(t_input));
	// if (!newlst)
	// return (NULL);
	newlst->options = (char **)malloc(sizeof(char *) * (3));
	newlst->options[0] = ft_strdup("wc");
	newlst->options[1] = "-w";
	newlst->options[2] = NULL;
	newlst->input = NULL;
	newlst->output = NULL;
	data->env = env;
	newlst->next = NULL;
	newlst->prev = NULL;
	lstadd_back_for_t_input(&command, newlst);
	return (command);
}

int	main(int ac, char **av, char **envp)
{
	char	*line;
	t_data	data;
	t_env	*env;
	int		i;

	i = 0;
	(void)ac;
	(void)av;
	env = NULL;
	data.current = NULL;
	build_or_add_env(envp, &env);
	while (i < 1)
	{
		line = readline("Minishell>");
		if (line == NULL || ft_strncmp(line, "exit", 4) == 0)
			ft_exit(1, line, env);
		add_history(line);
		data.current = initialise_test2(data.current, &data, env);
		data.current = initialise_test(data.current, &data, env);
		// data.current = initialise_test4(data.current, &data, env);
		// data.current = initialise_test3(data.current, &data, env);
		start_exec(&data, lstsize_for_t_input(data.current));
		env = data.env;
		free(line);
		ft_free_t_input(data.current);
		// if(utils.new_line == 1)
		rl_on_new_line();
		i++;
	}
	return (1);
} */

int main (void)
{
	
	char s[]="abc";
	
	printf("copy:%s\n", ft_strcpy_d_quote(s));
	return(0);
}
// main pour tester le HEREDOC
/* int	main(int ac, char **av, char **envp)
{
	i = 0;
	(void)ac;
	(void)av;
	data.current = NULL;
	env = NULL;
	build_or_add_env(envp, &env);
	data.env = env;
	while (i < 1)
	{
		data.current = initialise_test(data.current, &data, env);
		// data.current = initialise_test2(data.current, &data, env);
		// data.current = initialise_test3(data.current, &data, env);
		// data.current = initialise_test4(data.current, &data, env);
		// main_here_doc(&data, "EOF");
		mainv1(&data);
		// data.current = initialise_test(data.current, &data, env);
		// data.current = initialise_test2(data.current, &data, env);
		// data.current = initialise_test3(data.current, &data, env);
		// data.current = initialise_test4(data.current, &data, env);
		// ft_free_t_input(data.current);
		// if(utils.new_line == 1)
		// rl_on_new_line();
	}
	return (1);
} */
/*
	test de fonction de l'env avec BUILD_ADD_OR_ENV ET REMOVE_ENV
int	main(int ac, char **av, char **envp)
{
	t_utils	utils;
	t_env	*env;
	char *test[3];
	char *test2[2];
	(void)ac;
	(void)av;
	env = NULL;
	build_or_add_env(envp, &env);
	test[0] = "test=ty";
	test[1] = "ta=ty";
	test[2] = NULL;
	test2[0] = "testo";
	// test2[1] = "ta";
	test2[1] = NULL;
	build_or_add_env(test, &env);
	print_env(env);
	printf("\n\n\n\n\n\n\n\n\n");
	remove_env(&env, test2);
	print_env(env);
	while(1)
	{
		utils.line = readline("\x1b[32mMinishell>\x1b[0m");
		if (!utils.line)
			ft_exit(1, utils.line);
	//	if (!main_lexxing(line))
	//		return(0); //faire un truc ici
		add_history(utils.line);
		free(utils.line);
		// ft_free_struct (free la structure t_input)
		printf("sfsf\n");
		// if(utils.new_line == 1)
			// rl_on_new_line();
	}

	return (1);
} */
