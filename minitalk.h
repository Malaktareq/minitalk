/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malsharq <malsharq@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/06 19:03:09 by malsharq          #+#    #+#             */
/*   Updated: 2025/01/09 20:00:14 by malsharq         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# define _DEFAULT_SOURCE
# define _POSIX_SOURCE
# include "libft/includes/ft_printf.h"
# include "libft/includes/get_next_line.h"
# include "libft/includes/libft.h"
# include <signal.h>

typedef struct s_data
{
	unsigned char	ch;
	int				count;
	int				bits;
	int				number;
	int				is_allocated;
	int				index;
}					t_data;

void				printBits(unsigned char a);
void				fun(void);

#endif