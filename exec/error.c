/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
<<<<<<<< HEAD:exec/error.c
/*   Created: 2026/03/24 14:28:07 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/07 12:20:23 by tle-rhun         ###   ########.fr       */
========
/*   Created: 2026/04/08 15:09:29 by lverschu          #+#    #+#             */
/*   Updated: 2026/04/08 17:07:04 by lverschu         ###   ########.fr       */
>>>>>>>> a4b45aa9412e25a866be3de50dae615ee7e1c981:start/main.c
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
<<<<<<<< HEAD:exec/error.c

void	error_command(char *msg_error, int nb_exit)
{
	char	*final_msg_error;

	final_msg_error = ft_strjoin("bash: ", msg_error);
	ft_putstr_fd(final_msg_error, 2);
	ft_putstr_fd("\n", 2);
	// if (nb_exit != 1)
		free(msg_error);
	free(final_msg_error);
	exit(nb_exit);
}
========
 //FINIR CE MAIN
int main(int ac, char **av, char **envp)
{
	t_env	*env;
	t_data	data;
	char	*line;

	(void)ac;
	(void)av;
	env = NULL;
	build_or_add_env(envp, &env);
	data.env = env;
	data.first = NULL;
	data.current = NULL;
	while(1)
	{
		line = readline(">");
		if (line == NULL || ft_strncmp(line, "exit", 4) == 0 )
			ft_exit(1, line);
		add_history(line);
		main_lexxing(line, &data);
		ft_free_t_input(data.first);
		env = data.env;
		free(line);
	}
	return (0);
}





/*
int	main(int ac, char **av, char **envp)
{
	t_utils	utils;
	t_env	*env;
	t_input command;
	int i = 0;
	(void)ac;
	(void)av;
	env = NULL;
	build_or_add_env(envp, &env);
	while(i < 1)
	{
		utils.line = readline("\x1b[32mMinishell>\x1b[0m");
		if (utils.line == NULL || ft_strncmp(utils.line, "exit", 4) == 0 )
			ft_exit(1, utils.line);
		// printf("test\n");
		env = utils.env;  // resynchronise la tête
		add_history(utils.line);
		// utils.line = NULL;
		// if(utils.new_line == 1)
			rl_on_new_line();
		i++;
	}
	i = 0;
	while(i < 1)
	{
		utils.line = readline("\x1b[32mMinishella>\x1b[0m");
		if (utils.line == NULL || ft_strncmp(utils.line, "exit", 4) == 0 )
			ft_exit(1, utils.line);
		// printf("test\n");
		initialise_test2(&command, &utils, env);
		mainv1(&command);
		env = utils.env;  // resynchronise la tête
		ft_free_tab(command.options);
	//	if (!main_lexxing(line))
	//		return(0); //faire un truc ici
		add_history(utils.line);
		free(utils.line);
		// utils.line = NULL;
		// if(utils.new_line == 1)
			rl_on_new_line();
		i++;
	}

	return (1);
}*/
>>>>>>>> a4b45aa9412e25a866be3de50dae615ee7e1c981:start/main.c
