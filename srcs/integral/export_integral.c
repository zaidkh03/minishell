/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_integral.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 15:15:24 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/14 20:11:24 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	**split_env_assignment(const char *arg)
{
	char	**pair;
	char	*eq_pos;

	pair = malloc(sizeof(char *) * 3);
	if (!pair)
		return (NULL);
	eq_pos = ft_strchr(arg, '=');
	if (!eq_pos)
		return (NULL);
	pair[0] = ft_substr(arg, 0, eq_pos - arg);
	pair[1] = ft_substr(eq_pos + 1, 0, ft_strlen(eq_pos + 1));
	pair[2] = NULL;
	if (!pair[0] || !pair[1])
	{
		free_string_array(pair);
		return (NULL);
	}
	return (pair);
}

bool	is_valid_env_var_key(char *var)
{
	int	i;

	i = 0;
	if (ft_isalpha(var[i]) == 0 && var[i] != '_')
		return (false);
	i++;
	while (var[i] && var[i] != '=')
	{
		if (ft_isalnum(var[i]) == 0 && var[i] != '_')
			return (false);
		i++;
	}
	return (true);
}

static int	process_assignment(t_shell_data *shell, char *arg)
{
	char	**tmp;

	tmp = split_env_assignment(arg);
	if (!tmp)
		return (EXIT_FAILURE);
	update_env_variable(shell, tmp[0], tmp[1]);
	free_string_array(tmp);
	return (EXIT_SUCCESS);
}

static int	process_export_argument(t_shell_data *shell, char *arg)
{
	char	*empty_assignment;

	if (!is_valid_env_var_key(arg))
	{
		display_redirect_error("export", arg, "not a valid identifier", false);
		return (EXIT_FAILURE);
	}
	else if (ft_strchr(arg, '=') != NULL)
	{
		return (process_assignment(shell, arg));
	}
	else
	{
		if (!fetch_environment_var_value(shell->env, arg))
		{
			empty_assignment = ft_strjoin(arg, "=");
			update_env_variable(shell, arg, "");
			free(empty_assignment);
		}
	}
	return (EXIT_SUCCESS);
}

int	handle_export_builtin(t_shell_data *shell, char **args)
{
	int		i;
	int		ret;

	ret = EXIT_SUCCESS;
	i = 1;
	if (!args[i])
		return (handle_env_builtin(shell, NULL));
	while (args[i])
	{
		if (process_export_argument(shell, args[i]) != EXIT_SUCCESS)
			ret = EXIT_FAILURE;
		i++;
	}
	return (ret);
}
