/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_integral.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 15:14:24 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 18:09:58 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	insert_or_replace_env(t_shell_data *shell, char *entry, int index)
{
	if (index != -1 && shell->env[index])
	{
		free_safe_2(shell->env[index]);
		shell->env[index] = entry;
	}
	else
	{
		index = var_count(shell->env);
		shell->env = resize_env_array(shell, index + 1);
		if (!shell->env)
		{
			free_safe_2(entry);
			return (false);
		}
		shell->env[index] = entry;
	}
	return (true);
}

bool	update_env_variable(t_shell_data *shell, char *key, char *value)
{
	int		index;
	char	*entry;

	if (!key)
		return (false);
	index = find_environment_var_index(shell->env, key);
	entry = build_env_entry(key, value);
	if (!entry)
		return (false);
	return (insert_or_replace_env(shell, entry, index));
}

static void	sync_working_directories(t_shell_data *shell, char *new_pwd)
{
	char	*old_pwd_env;

	old_pwd_env = fetch_environment_var_value(shell->env, "PWD");
	update_env_variable(shell, "OLDPWD", old_pwd_env);
	update_env_variable(shell, "PWD", new_pwd);
	if (shell->previous_directory)
	{
		free_safe_2(shell->previous_directory);
		shell->previous_directory = ft_strdup(shell->current_directory);
	}
	if (shell->current_directory)
	{
		free_safe_2(shell->current_directory);
		shell->current_directory = ft_strdup(new_pwd);
	}
	free_safe_2(new_pwd);
}

static bool	report_chdir_error(const char *path)
{
	if (errno == ESTALE)
		errno = ENOENT;
	display_redirect_error("cd", path, strerror(errno), false);
	return (false);
}

bool	change_directory(t_shell_data *shell, const char *target_path)
{
	char	cwd_buffer[PATH_MAX];
	char	*resolved_path;
	char	*temp;

	resolved_path = NULL;
	temp = NULL;
	if (chdir(target_path) != 0)
		return (report_chdir_error(target_path));
	resolved_path = getcwd(cwd_buffer, PATH_MAX);
	if (!resolved_path)
	{
		display_redirect_error("cd: error retrieving current directory",
			"getcwd: cannot access parent directories", strerror(errno), false);
		resolved_path = ft_strjoin(shell->current_directory, "/");
		temp = resolved_path;
		resolved_path = ft_strjoin(temp, target_path);
		free_safe_2(temp);
	}
	else
	{
		resolved_path = ft_strdup(cwd_buffer);
	}
	sync_working_directories(shell, resolved_path);
	return (true);
}
