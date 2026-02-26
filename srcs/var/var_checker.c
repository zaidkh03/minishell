/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   var_checker.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 14:33:56 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 16:43:39 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	check_for_operator_errors(t_token *node)
{
	t_token	*prev;

	prev = node->prev;
	while (prev && prev->token_type == SPACES)
		prev = prev->prev;
	if (!prev)
		return (false);
	if ((node->token_type >= PIPE && node->token_type <= APPEND)
		&& (prev->token_type >= PIPE && prev->token_type <= APPEND))
		return (true);
	if (node->token_type == END && prev->token_type >= PIPE)
		return (true);
	return (false);
}

static void	check_and_mark_variable_token(t_token *current)
{
	int	i;

	i = 0;
	while (current->token_value[i] != '\0')
	{
		if (current->token_value[i] == '$' && (!current->prev
				|| current->prev->token_type != HEREDOC))
		{
			current->token_type = VAR;
			break ;
		}
		i++;
	}
}

static int	check_and_handle_operator_error(t_token *current)
{
	char	*error_context;

	if (check_for_operator_errors(current))
	{
		if (current->token_type == END)
			error_context = "newline";
		else
			error_context = current->token_value;
		error_msg("Unexpected token", error_context, true);
		return (FAILURE);
	}
	return (SUCCESS);
}

static int	process_token_list(t_token **list)
{
	t_token	*current;

	current = *list;
	while (current != NULL)
	{
		check_and_mark_variable_token(current);
		if (check_and_handle_operator_error(current) == FAILURE)
			return (FAILURE);
		current = current->next;
	}
	return (SUCCESS);
}

int	validate_and_process_var(t_token **tokens)
{
	char	*error_message;

	if (*tokens == NULL || (*tokens)->token_type == PIPE)
	{
		if (*tokens && (*tokens)->token_value)
			error_message = (*tokens)->token_value;
		else
			error_message = "UNKNOWN";
		error_msg("Unexpected token", error_message, true);
		return (FAILURE);
	}
	return (process_token_list(tokens));
}
