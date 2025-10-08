/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-vda <jose-vda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 11:23:43 by jose-vda          #+#    #+#             */
/*   Updated: 2025/07/23 20:42:07 by jose-vda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_data
{
	int		i;
	int		len;
	int		index;
	char	c;
	char	*str;
}			t_data;

void		ft_putstr_nbr(char *s, int nbr);
int			ft_atoi(const char *s);
int			ft_strlen(char *s);

#endif