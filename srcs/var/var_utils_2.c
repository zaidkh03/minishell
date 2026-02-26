/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   var_utils_2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 14:34:13 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 17:41:28 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	copy_var_value(char *dst, char *src, int *j)
{
	int	k;

	k = 0;
	while (src[k])
		dst[(*j)++] = src[k++];
}

void	fill_new_token_string(char *new_str, char *old,
	char *value, int index)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (old[i])
	{
		if (old[i] == '$' && i == index)
		{
			copy_var_value(new_str, value, &j);
			i += get_env_key_length(old + index) + 1;
			if (!old[i])
				break ;
		}
		new_str[j++] = old[i++];
	}
	new_str[j] = '\0';
}
