/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_input_command.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 14:59:34 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 16:50:33 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	process_input_command(t_shell_data *data_shell)
{
	if (data_shell->input_line == NULL)
		handle_exit_builtin(data_shell, NULL);
	else if (ft_strlen(data_shell->input_line) == 0)
		return (false);
	else if (is_all_whitespace(data_shell->input_line))
		return (true);
	add_history(data_shell->input_line);
	if (tokenize_input(data_shell, data_shell->input_line) == FAILURE)
		return (false);
	if (!data_shell->tokens || data_shell->tokens->token_type == END)
		return (false);
	if (validate_and_process_var(&data_shell->tokens) == FAILURE)
		return (false);
	expand_env_variables(data_shell, &data_shell->tokens);
	process_token_quotes(data_shell);
	build_command_list(data_shell, data_shell->tokens);
	return (true);
}
