/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_integral_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 18:04:58 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 18:08:57 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*build_env_entry(const char *key, const char *value)
{
	char	*joined_value;
	char	*full_entry;

	if (!value)
		value = "";
	joined_value = ft_strjoin("=", value);
	if (!joined_value)
		return (NULL);
	full_entry = ft_strjoin(key, joined_value);
	free_safe_2(joined_value);
	return (full_entry);
}

static int	handle_cd_home(t_shell_data *shell)
{
	char	*target_path;

	target_path = fetch_environment_var_value(shell->env, "HOME");
	if (!target_path || *target_path == '\0' || ft_isspace(*target_path))
	{
		display_redirect_error("cd", NULL, "HOME not set", EXIT_FAILURE);
		return (EXIT_FAILURE);
	}
	return (!change_directory(shell, target_path));
}

static int	handle_cd_oldpwd(t_shell_data *shell)
{
	char	*target_path;

	target_path = fetch_environment_var_value(shell->env, "OLDPWD");
	if (!target_path)
	{
		display_redirect_error("cd", NULL, "OLDPWD not set", EXIT_FAILURE);
		return (EXIT_FAILURE);
	}
	return (!change_directory(shell, target_path));
}

int	handle_cd_builtin(t_shell_data *shell, char **arguments)
{
	if (!arguments || !arguments[1]
		|| ft_isspace(arguments[1][0]) || arguments[1][0] == '\0'
		|| ft_strncmp(arguments[1], "--", 3) == 0)
		return (handle_cd_home(shell));
	if (arguments[2])
	{
		display_redirect_error("cd", NULL, "too many arguments", EXIT_FAILURE);
		return (EXIT_FAILURE);
	}
	if (ft_strncmp(arguments[1], "-", 2) == 0)
		return (handle_cd_oldpwd(shell));
	return (!change_directory(shell, arguments[1]));
}
