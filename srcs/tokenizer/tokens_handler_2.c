/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_handler_2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 14:59:22 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 17:51:19 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	is_separator(char *str, int i)
{
	if (((str[i] > 8 && str[i] < 14) || str[i] == 32))
		return (SPACES);
	else if (str[i] == '|')
		return (PIPE);
	else if (str[i] == '<' && str[i + 1] == '<')
		return (HEREDOC);
	else if (str[i] == '>' && str[i + 1] == '>')
		return (APPEND);
	else if (str[i] == '<')
		return (INPUT);
	else if (str[i] == '>')
		return (TRUNC);
	else if (str[i] == '\0')
		return (END);
	else
		return (0);
}

t_token	*create_new_token(char *str, char *str_backup, int type, int status)
{
	t_token	*new_token;

	new_token = malloc(sizeof(t_token) * 1);
	if (!(new_token))
		return (NULL);
	new_token->token_value = str;
	new_token->str_original = str_backup;
	new_token->variable_exists = false;
	new_token->token_type = type;
	new_token->execution_status = status;
	new_token->join = false;
	new_token->prev = NULL;
	new_token->next = NULL;
	return (new_token);
}

void	add_token_to_list(t_token **list, t_token *new_token)
{
	t_token	*current;

	current = *list;
	if (current == NULL)
	{
		*list = new_token;
		return ;
	}
	if (list && *list && new_token)
	{
		while (current->next != NULL)
			current = current->next;
		current->next = new_token;
		new_token->prev = current;
	}
}

static int	handle_unterminated_quotes(int parse_state)
{
	if (parse_state == DQUOTE)
		error_msg("unexpected EOF while looking for matching", "\"", true);
	else if (parse_state == SQUOTE)
		error_msg("unexpected EOF while looking for matching", "\'", true);
	error_msg("syntax error", "unexpected end of file", false);
	return (1);
}

int	tokenize_input(t_shell_data *shell, char *input_line)
{
	int	index;
	int	input_len;
	int	token_start;
	int	parse_state;

	index = -1;
	token_start = 0;
	input_len = ft_strlen(input_line);
	parse_state = DEFAULT;
	while (++index <= input_len)
	{
		parse_state = update_parsing_status(parse_state, input_line, index);
		if (parse_state == DEFAULT)
			token_start = extract_token_or_delimiter(&index, input_line,
					token_start, shell);
	}
	if (parse_state != DEFAULT)
		return (handle_unterminated_quotes(parse_state));
	return (0);
}
