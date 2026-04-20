/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 11:09:37 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/20 14:27:02 by lverschu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstiter(t_list *lst, void (*f)(void *))
{
	if (!lst || !f)
		return ;
	while (lst)
	{
		f(lst->content);
		lst = lst->next;
	}
}
/* void ft_lstmodif(void *content)
{
	char	*str;

	// On caste le pointeur void* en pointeur de char*
	str = (char *)content;
	// On modifie le premier caractère de la chaîne
	if (str && *str)
		str[3] = 'X';
}
*/