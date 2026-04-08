/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:33:34 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/07 18:23:01 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

//command va stocker la commande [verifier avec access qu elle existe]
//options va stocker les options ('-') [verifier sa position]
//input va verifier les input (notamment <<, >>, <, >, |)
//output (voir ci-dessus)
//next et prev pour acceder au output

typedef enum e_redir{
	WORD,
	PIPE,
	REDIR_IN,
	REDIR_OUT,
	HEREDOC,
	APPEND,
	S_QUOTE,
	D_QUOTE,
	NONE
}	t_redir;

typedef struct	s_input {
	char			*command;
	char			**options;
	char			*input;
	char			*output;
	t_redir			type;
	struct s_input	*next;
	struct s_input	*prev;
}	t_input;

#endif

// en bouclant dans l'env si elle n'y est pas alors regarder si elle fait partie de celle-la:

	// echo with option -n
	// cd with only a relative or absolute path
	// pwd with no options
	// export with no options
	// unset with no options
	// env with no options or arguments
	// exit with no options

//1 - verif si la commande existe,
//2 - verif si les options exite,
//3 - verif si l input existe,

//test.txt < ls | wc -w > test.txt
//access(path, option ) pour determiner si c est un fichier ou commande
//t_input[0]		t_input[1]
