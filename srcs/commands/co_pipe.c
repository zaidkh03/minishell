/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   co_pipe.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 15:43:26 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 17:56:27 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	handle_pipe_token(t_command **command_list, t_token **token_stream)
{
	t_command	*current_command;

	current_command = get_last_command_node(*command_list);
	current_command->pipe_output = true;
	append_command_node(&current_command, create_new_command(false));
	*token_stream = (*token_stream)->next;
}

void	free_string_array(char **arr)
{
	int	i;

	i = 0;
	if (!arr)
		return ;
	while (arr[i])
	{
		free_safe((void **)&arr[i]);
		i++;
	}
	free_safe((void **)&arr);
}
