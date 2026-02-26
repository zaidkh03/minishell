/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_execution_utils_2.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 17:57:49 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 18:00:25 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	cleanup_shell_state(t_shell_data *shell, bool full_cleanup)
{
	if (shell && shell->input_line)
	{
		free_safe_2(shell->input_line);
		shell->input_line = NULL;
	}
	if (shell && shell->tokens)
		clear_token_list(&shell->tokens, &free_safe_2);
	if (shell && shell->cmd)
		free_command_list(&shell->cmd, &free_safe_2);
	if (full_cleanup)
	{
		if (shell && shell->current_directory)
			free_safe_2(shell->current_directory);
		if (shell && shell->previous_directory)
			free_safe_2(shell->previous_directory);
		if (shell && shell->env)
			free_string_array(shell->env);
		rl_clear_history();
	}
}

void	free_command_node(t_command *node, void (*del)(void *))
{
	if (!node)
		return ;
	if (node->command)
		del(node->command);
	if (node->args)
		free_string_array(node->args);
	if (node->pipe_fd)
		del(node->pipe_fd);
	if (node->io_fds)
		release_redirect_resources(node->io_fds);
	del(node);
}

void	free_command_list(t_command **head, void (*del)(void *))
{
	t_command	*next;

	if (!head || !*head)
		return ;
	while (*head)
	{
		next = (*head)->next;
		free_command_node(*head, del);
		*head = next;
	}
}
