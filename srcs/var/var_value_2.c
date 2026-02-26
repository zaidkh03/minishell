/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   var_value_2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 14:34:17 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 14:34:17 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*find_env_value(t_shell_data *shell, char *key)
{
	int	i;
	int	key_len;

	i = 0;
	key_len = ft_strlen(key);
	while (shell->env[i])
	{
		if (ft_strncmp(shell->env[i], key, key_len) == 0
			&& shell->env[i][key_len] == '=')
		{
			return (ft_strdup(shell->env[i] + key_len + 1));
		}
		i++;
	}
	return (NULL);
}

static bool	env_key_exists(t_shell_data *shell, char *key)
{
	int	i;
	int	key_len;

	i = 0;
	key_len = ft_strlen(key);
	while (shell->env[i])
	{
		if (ft_strncmp(shell->env[i], key, key_len) == 0
			&& shell->env[i][key_len] == '=')
			return (true);
		i++;
	}
	return (false);
}

int	get_env_key_length(char *str)
{
	int	i;
	int	len;

	i = 0;
	len = 0;
	while (str[i] && str[i] != '$')
		i++;
	i++;
	if (str[i] == '?' || (str[i] >= '0' && str[i] <= '9'))
		return (1);
	while (str[i] && is_valid_var_char(str[i]))
	{
		len++;
		i++;
	}
	return (len);
}

static char	*extract_env_key(char *str)
{
	int		start;
	int		len;
	char	*key;

	start = 0;
	len = get_env_key_length(str);
	while (str[start] && str[start] != '$')
		start++;
	key = ft_substr(str, start + 1, len);
	if (!key)
		return (NULL);
	return (key);
}

char	*get_expanded_value(t_token *token, char *str, t_shell_data *shell)
{
	char	*key;
	char	*value;

	key = extract_env_key(str);
	value = NULL;
	if (!key)
		return (NULL);
	if (key[0] == '?' && key[1] == '\0')
	{
		value = ft_itoa(g_code);
	}
	else if (env_key_exists(shell, key))
	{
		if (token)
			token->variable_exists = true;
		value = find_env_value(shell, key);
	}
	free_safe((void **)&key);
	return (value);
}
