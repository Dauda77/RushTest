/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_util.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wlecon <wlecon@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 10:32:44 by wlecon            #+#    #+#             */
/*   Updated: 2026/02/15 06:59:22 by mdauda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft.h"

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_putstr(char *str)
{
	int	index;

	index = 0;
	while (str[index] != '\0')
	{
		ft_putchar(str[index]);
		index++;
	}
}

char	*ft_strdup(char *src)
{
	// returning a new string
	char	*newstr; 
	int	index;
	int	length;

	length = 0;
	// ft_strlen function to know how long our string is 
	while (src[length])
		length++;

	if (!(newstr = (char*)malloc(sizeof(char) * length + 1)))
		return NULL;
	index = 0;
	//loop, to iterate both sides at once and do the copying
	while (*src)
		newstr[index++] = *src++;
	// Taking care of our null terminator
	newstr[index] = '\0';
	return (newstr);
}


