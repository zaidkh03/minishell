/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 15:44:13 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 16:55:17 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	assign_command_args_if_missing(t_shell_data *data_shell)
{
	t_command	*current;

	current = data_shell->cmd;
	if (!data_shell || !current)
		return ;
	while (current)
	{
		if (current->command && !current->args)
		{
			current->args = malloc(sizeof(char *) * 2);
			if (!current->args)
				return ;
			current->args[0] = ft_strdup(current->command);
			current->args[1] = NULL;
		}
		current = current->next;
	}
}

static void	process_token(t_shell_data *data_shell,
	t_token **token_ptr, t_token *first_token)
{
	if (*token_ptr == first_token)
		append_command_node(&data_shell->cmd, create_new_command(false));
	if ((*token_ptr)->token_type == WORD || (*token_ptr)->token_type == VAR)
		parse_command_tokens(&data_shell->cmd, token_ptr);
	else if ((*token_ptr)->token_type == INPUT)
		handle_input_redirection(&data_shell->cmd, token_ptr);
	else if ((*token_ptr)->token_type == TRUNC)
		handle_output_truncation(&data_shell->cmd, token_ptr);
	else if ((*token_ptr)->token_type == HEREDOC)
		handle_heredoc_redirection(data_shell, &data_shell->cmd, token_ptr);
	else if ((*token_ptr)->token_type == APPEND)
		handle_output_append(&data_shell->cmd, token_ptr);
	else if ((*token_ptr)->token_type == PIPE)
		handle_pipe_token(&data_shell->cmd, token_ptr);
}

void	build_command_list(t_shell_data *data_shell, t_token *tokens)
{
	t_token	*current_token;

	current_token = tokens;
	if (!current_token || current_token->token_type == END)
		return ;
	while (current_token)
	{
		if (current_token->token_type == END)
			break ;
		process_token(data_shell, &current_token, tokens);
	}
	assign_command_args_if_missing(data_shell);
}
