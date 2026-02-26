/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   co_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 15:43:38 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 17:56:21 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	clear_token_list(t_token **lst, void (*del)(void *))
{
	t_token	*tmp;

	tmp = NULL;
	while (*lst != NULL)
	{
		tmp = (*lst)->next;
		delete_token_node(*lst, del);
		*lst = tmp;
	}
}

static void	append_token_node(t_token **token_list, t_token *new_token)
{
	t_token	*cursor;

	if (!token_list || !new_token)
		return ;
	if (!*token_list)
	{
		*token_list = new_token;
		return ;
	}
	cursor = *token_list;
	while (cursor->next)
		cursor = cursor->next;
	cursor->next = new_token;
	new_token->prev = cursor;
}

static t_token	*manual_token_create(char *str, char *str_backup, int type,
		int status)
{
	t_token	*new_node;

	new_node = malloc(sizeof(t_token) * 1);
	if (!(new_node))
		return (NULL);
	new_node->token_value = str;
	new_node->str_original = str_backup;
	new_node->variable_exists = false;
	new_node->token_type = type;
	new_node->execution_status = status;
	new_node->join = false;
	new_node->prev = NULL;
	new_node->next = NULL;
	return (new_node);
}

static t_token	*build_token_list_from_split(char **split_parts)
{
	t_token	*token_list;
	int		i;

	token_list = NULL;
	i = 0;
	if (split_parts[1])
		token_list = manual_token_create(ft_strdup(split_parts[1]),
				NULL, WORD, DEFAULT);
	while (split_parts[++i])
		append_token_node(&token_list,
			manual_token_create(ft_strdup(split_parts[i]),
				NULL, WORD, DEFAULT));
	append_token_node(&token_list, manual_token_create(NULL,
			NULL, END, DEFAULT));
	return (token_list);
}

void	split_var_token_as_command(t_command *last_command, char *cmd_string)
{
	t_token	*token_list;
	t_token	*original_head;
	char	**split_parts;

	split_parts = ft_split(cmd_string, ' ');
	if (!split_parts)
		return ;
	last_command->command = ft_strdup(split_parts[0]);
	token_list = build_token_list_from_split(split_parts);
	original_head = token_list;
	build_command_arguments(&token_list, last_command);
	clear_token_list(&original_head, &free_safe_2);
	free_string_array(split_parts);
}
