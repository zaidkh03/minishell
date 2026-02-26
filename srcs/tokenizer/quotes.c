/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 14:59:30 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 16:52:18 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	has_quotes(const char *str)
{
	while (*str)
	{
		if (*str == '\'' || *str == '"')
		{
			return (true);
		}
		str++;
	}
	return (false);
}

int	calculate_unquoted_length(const char *input)
{
	int	len;
	int	i;
	int	quote;

	len = 0;
	i = 0;
	quote = DEFAULT;
	while (input[i])
	{
		if ((input[i] == '"' || input[i] == '\'') && quote == DEFAULT)
		{
			if (input[i] == '\'')
				quote = SQUOTE;
			else
				quote = DQUOTE;
		}
		else if ((input[i] == '\'' && quote == SQUOTE) || (input[i] == '"'
				&& quote == DQUOTE))
			quote = DEFAULT;
		else
			len++;
		i++;
	}
	return (len + 1);
}

static void	copy_without_quotes(char *dst, const char *src)
{
	int	i;
	int	j;
	int	quote;

	i = 0;
	j = 0;
	quote = DEFAULT;
	while (src[i])
	{
		if ((src[i] == '\'' || src[i] == '"') && quote == DEFAULT)
		{
			if (src[i] == '\'')
				quote = SQUOTE;
			else
				quote = DQUOTE;
		}
		else if ((src[i] == '\'' && quote == SQUOTE)
			|| (src[i] == '"' && quote == DQUOTE))
			quote = DEFAULT;
		else
			dst[j++] = src[i];
		i++;
	}
	dst[j] = '\0';
}

void	strip_quotes_from_token(t_token **token)
{
	char	*cleaned;
	int		new_len;

	new_len = calculate_unquoted_length((*token)->token_value);
	cleaned = malloc(sizeof(char) * new_len);
	if (!cleaned)
		return ;
	copy_without_quotes(cleaned, (*token)->token_value);
	free_safe((void **)&((*token)->token_value));
	(*token)->token_value = cleaned;
}

int	process_token_quotes(t_shell_data *data_shell)
{
	t_token	*current;

	current = data_shell->tokens;
	while (current)
	{
		if (has_quotes(current->token_value) && (!current->prev
				|| current->prev->token_type != HEREDOC))
		{
			strip_quotes_from_token(&current);
		}
		current = current->next;
	}
	return (0);
}
