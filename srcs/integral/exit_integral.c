/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_integral.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 15:17:29 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 18:03:42 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	atoi_long(const char *str, bool *error)
{
	unsigned long long	num;
	int					neg;
	int					i;

	num = 0;
	neg = 1;
	i = 0;
	while (ft_isspace(str[i]))
		i++;
	if (str[i] == '+')
		i++;
	else if (str[i] == '-')
	{
		neg = -1;
		i++;
	}
	while (ft_isdigit(str[i]))
	{
		num = num * 10 + (str[i] - '0');
		if (out_range(neg, num, error))
			break ;
		i++;
	}
	return ((int)(num * neg));
}

int	resolve_exit_code(char *arg, bool *error)
{
	int	i;
	int	result;

	i = 0;
	*error = false;
	if (!arg)
		return (g_code);
	while (ft_isspace(arg[i]))
		i++;
	if (arg[i] == '\0')
		return (*error = true, 2);
	if (arg[i] == '+' || arg[i] == '-')
		i++;
	if (!ft_isdigit(arg[i]))
		return (*error = true, 2);
	while (ft_isdigit(arg[i]))
		i++;
	while (ft_isspace(arg[i]))
		i++;
	if (arg[i] != '\0')
		return (*error = true, 2);
	result = atoi_long(arg, error);
	return ((unsigned char)result);
}

static bool	is_part_of_pipeline(t_shell_data *shell)
{
	t_command	*current_cmd;

	current_cmd = shell->cmd;
	if (!current_cmd)
		return (false);
	return (current_cmd->next || current_cmd->prev);
}

static int	validate_exit_args(char **arguments, int *code, bool *has_error)
{
	if (!arguments || !arguments[1])
	{
		*code = g_code;
		return (0);
	}
	*code = resolve_exit_code(arguments[1], has_error);
	if (*has_error)
	{
		display_redirect_error("exit", arguments[1],
			"numeric argument required", false);
		*code = 2;
		return (0);
	}
	if (arguments[2])
	{
		display_redirect_error("exit", NULL, "too many arguments", false);
		return (1);
	}
	return (0);
}

int	handle_exit_builtin(t_shell_data *shell, char **arguments)
{
	int		code;
	bool	has_error;
	bool	is_quiet;

	is_quiet = is_part_of_pipeline(shell);
	has_error = false;
	if (!is_quiet && shell->is_active)
		ft_putendl_fd("exit", STDERR_FILENO);
	if (validate_exit_args(arguments, &code, &has_error))
		return (1);
	terminate_shell(shell, code);
	return (2);
}
