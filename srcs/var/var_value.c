/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   var_value.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 14:38:21 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 17:43:12 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*rebuild_token_string(t_token **node, char *old,
	char *value, int index)
{
	int		new_len;
	char	*new_str;

	new_len = ft_strlen(old) - get_env_key_length(old + index)
		+ ft_strlen(value);
	new_str = malloc(new_len + 1);
	if (!new_str)
		return (NULL);
	fill_new_token_string(new_str, old, value, index);
	free_safe((void **)&(*node)->token_value);
	(*node)->token_value = new_str;
	return (new_str);
}

static int	remove_variable_reference(t_token **node, char *str, int index)
{
	int		i;
	int		j;
	int		len;
	char	*new_str;

	i = 0;
	j = 0;
	len = ft_strlen(str) - get_env_key_length(str + index);
	new_str = malloc(len + 1);
	if (!new_str)
		return (1);
	while (str[i])
	{
		if (str[i] == '$' && i == index)
		{
			i += get_env_key_length(str + index) + 1;
			if (!str[i])
				break ;
		}
		new_str[j++] = str[i++];
	}
	new_str[j] = '\0';
	free_safe((void **)&(*node)->token_value);
	(*node)->token_value = new_str;
	return (0);
}

static int	substitute_variable_value(t_token **node, char *replacement,
		int pos)
{
	if (!replacement)
	{
		if (remove_variable_reference(node, (*node)->token_value, pos))
		{
			free_safe((void **)&replacement);
			return (1);
		}
	}
	else
	{
		if (!rebuild_token_string(node, (*node)->token_value, replacement, pos))
		{
			free_safe((void **)&replacement);
			return (1);
		}
	}
	free_safe((void **)&replacement);
	return (0);
}

static void	handle_env_expansion(t_token **node, t_shell_data *data_shell)
{
	int		i;
	char	*expanded_value;

	i = 0;
	while ((*node)->token_value[i])
	{
		track_quote_state(node, (*node)->token_value[i]);
		if ((*node)->token_value[i] == '$'
			&& !is_special_char_after_dollar((*node)->token_value[i + 1])
			&& !is_dollar_enclosed_by_quotes((*node)->token_value, i)
			&& ((*node)->execution_status == DEFAULT
				|| (*node)->execution_status == DQUOTE))
		{
			expanded_value = get_expanded_value(*node,
					(*node)->token_value + i, data_shell);
			substitute_variable_value(node, expanded_value, i);
		}
		else
			i++;
	}
}

int	expand_env_variables(t_shell_data *data_shell, t_token **tokens)
{
	t_token	*node;

	node = *tokens;
	while (node)
	{
		if (node->token_type == VAR)
			handle_env_expansion(&node, data_shell);
		node = node->next;
	}
	return (0);
}
