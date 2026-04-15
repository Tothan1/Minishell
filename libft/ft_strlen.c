/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 18:14:55 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/04/15 20:30:44 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s || !s[i])
		return (0);
	while (s[i])
		i++;
	return (i);
}

/* #include <stdio.h>
int	main(void)
	{
	const char str[] = "salut";
	printf("%zu", ft_strlen(str));
	return (0);
} */