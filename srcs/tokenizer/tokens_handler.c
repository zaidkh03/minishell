/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 14:59:17 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 17:51:30 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	save_double_separator(t_token **token_lst,
	char *str, int index, int type)
{
	char	*sep;
	int		i;

	sep = malloc(sizeof(char) * 3);
	i = 0;
	if (!sep)
		return (1);
	while (i < 2)
		sep[i++] = str[index++];
	sep[i] = '\0';
	add_token_to_list(token_lst, create_new_token(sep, NULL, type, DEFAULT));
	return (0);
}

static int	save_single_separator(t_token **token_lst,
	char *str, int index, int type)
{
	char	*sep;
	int		i;

	sep = malloc(sizeof(char) * 2);
	i = 0;
	if (!sep)
		return (1);
	while (i < 1)
		sep[i++] = str[index++];
	sep[i] = '\0';
	add_token_to_list(token_lst, create_new_token(sep, NULL, type, DEFAULT));
	return (0);
}

int	save_separator(t_token **token_lst, char *str, int index, int type)
{
	if (type == APPEND || type == HEREDOC)
		return (save_double_separator(token_lst, str, index, type));
	else
		return (save_single_separator(token_lst, str, index, type));
}

int	store_token_word(t_token **token_list, char *input, int end_index,
		int begin_index)
{
	int		char_index;
	char	*word_segment;

	char_index = 0;
	word_segment = malloc(sizeof(char) * (end_index - begin_index + 1));
	if (!word_segment)
		return (1);
	while (begin_index < end_index)
	{
		word_segment[char_index] = input[begin_index];
		begin_index++;
		char_index++;
	}
	word_segment[char_index] = '\0';
	add_token_to_list(token_list, create_new_token(word_segment,
			ft_strdup(word_segment), WORD, DEFAULT));
	return (0);
}

int	extract_token_or_delimiter(int *index_ptr, char *input, int token_start,
		t_shell_data *shell)
{
	int	token_type;

	token_type = is_separator(input, (*index_ptr));
	if (token_type)
	{
		if ((*index_ptr) != 0 && is_separator(input, (*index_ptr) - 1) == 0)
			store_token_word(&shell->tokens, input, (*index_ptr), token_start);
		if (token_type == APPEND || token_type == HEREDOC || token_type == PIPE
			|| token_type == INPUT || token_type == TRUNC || token_type == END)
		{
			save_separator(&shell->tokens, input, (*index_ptr), token_type);
			if (token_type == APPEND || token_type == HEREDOC)
				(*index_ptr)++;
		}
		token_start = (*index_ptr) + 1;
	}
	return (token_start);
}
