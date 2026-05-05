/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoll.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 13:47:11 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/05 16:36:09 by tle-rhun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_isspace(char c)
{
	if ((c == 32) || (c >= 9 && c <= 13))
		return (1);
	return (0);
}

long long	ft_atoll(const char *str)
{
	int			i;
	int			sign;
	long long	nb;

	i = 0;
	sign = 1;
	nb = 0;
	while (ft_isspace(str[i]))
		i++;
	if (str[i] == '-')
		sign *= -1;
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i] <= '9' && str[i] >= '0')
	{
		if (nb > __LONG_LONG_MAX__ / 10 || (nb == __LONG_LONG_MAX__ / 10
				&& ((str[i] - '0' > 7 && sign == 1) || (str[i] - '0' > 8
						&& sign == -1))))
			errno = ERANGE;
		nb = nb * 10 + str[i] - '0';
		i++;
	}
	nb = sign * nb;
	return (nb);
}

/* #include <stdlib.h>
#include <stdio.h>

int main ( void ){
	char str[]="9223372036854775808";
	printf("%lld", ft_atoi(str));
//     printf("%d", atoi(str));
	return(0);
} */