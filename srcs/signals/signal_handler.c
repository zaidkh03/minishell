/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <zalkhali@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 15:06:12 by zalkhali          #+#    #+#             */
/*   Updated: 2025/05/10 17:48:04 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	handle_interactive_interrupt(int sig_number)
{
	(void)sig_number;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	deactivate_sigquit(void)
{
	signal(SIGQUIT, SIG_IGN);
}

void	configure_interactive_signals(void)
{
	deactivate_sigquit();
	signal(SIGINT, handle_interactive_interrupt);
}

void	new_line(int sig_name)
{
	(void)sig_name;
	rl_on_new_line();
}

void	ignore_command_signals(void)
{
	signal(SIGINT, new_line);
	signal(SIGQUIT, new_line);
}
