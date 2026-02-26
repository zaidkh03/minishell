/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_integral.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 15:15:33 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 18:04:29 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	handle_env_builtin(t_shell_data *shell, char **arguments)
{
	int	index;

	index = 0;
	if (arguments && arguments[1])
	{
		display_redirect_error("env", NULL, "too many arguments", false);
		return (2);
	}
	if (!shell->env)
		return (EXIT_FAILURE);
	while (shell->env[index])
		ft_putendl_fd(shell->env[index++], STDOUT_FILENO);
	return (EXIT_SUCCESS);
}

bool	out_range(int neg, unsigned long long num, bool *error)
{
	if ((neg == 1 && num > LONG_MAX) || (neg == -1
			&& num > (unsigned long)LONG_MAX + 1))
		*error = true;
	return (*error);
}
