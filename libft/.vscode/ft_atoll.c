/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoll.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 13:47:11 by tle-rhun          #+#    #+#             */
/*   Updated: 2026/05/10 01:11:08 by lverschu         ###   ########.fr       */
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
