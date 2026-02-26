/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unsigned.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/03 18:39:07 by oalmasou          #+#    #+#             */
/*   Updated: 2025/05/10 18:22:39 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_unsigned(unsigned int num)
{
	char	buffer[11];
	int		i;

	i = 10;
	buffer[i] = '\0';
	if (num == 0)
	{
		buffer[--i] = '0';
	}
	while (num != 0)
	{
		buffer[--i] = (num % 10) + '0';
		num /= 10;
	}
	return (write(1, &buffer[i], 10 - i));
}
