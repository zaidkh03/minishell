/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_execution_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 15:21:24 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 18:00:16 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	backup_fd(int fd, int *backup, const char *label)
{
	*backup = dup(fd);
	if (*backup == -1)
	{
		display_redirect_error("dup", label, strerror(errno), false);
		return (false);
	}
	return (true);
}

static bool	apply_fd_redirect(int new_fd, int target_fd, const char *file)
{
	if (new_fd != -1 && dup2(new_fd, target_fd) == -1)
	{
		display_redirect_error("dup2", file, strerror(errno), false);
		return (false);
	}
	return (true);
}

bool	apply_io_redirection(t_io_redirect *redirects)
{
	bool	success;

	if (!redirects)
		return (true);
	success = backup_fd(STDIN_FILENO, &redirects->stdin_backup, "stdin backup")
		&& backup_fd(STDOUT_FILENO, &redirects->stdout_backup,
			"stdout backup");
	if (!apply_fd_redirect(redirects->input_fd, STDIN_FILENO,
			redirects->input_file))
		success = false;
	if (!apply_fd_redirect(redirects->output_fd, STDOUT_FILENO,
			redirects->output_file))
		success = false;
	return (success);
}

bool	restore_std_fds(t_io_redirect *redirect)
{
	bool	success;

	success = true;
	if (!redirect)
		return (success);
	if (redirect->stdin_backup != -1)
	{
		if (dup2(redirect->stdin_backup, STDIN_FILENO) == -1)
			success = false;
		close(redirect->stdin_backup);
		redirect->stdin_backup = -1;
	}
	if (redirect->stdout_backup != -1)
	{
		if (dup2(redirect->stdout_backup, STDOUT_FILENO) == -1)
			success = false;
		close(redirect->stdout_backup);
		redirect->stdout_backup = -1;
	}
	return (success);
}

void	release_redirect_resources(t_io_redirect *redirect)
{
	if (!redirect)
		return ;
	restore_std_fds(redirect);
	if (redirect->heredoc_tag)
	{
		unlink(redirect->input_file);
		free_safe_2(redirect->heredoc_tag);
	}
	if (redirect->input_file)
		free_safe_2(redirect->input_file);
	if (redirect->output_file)
		free_safe_2(redirect->output_file);
	free_safe_2(redirect);
}
