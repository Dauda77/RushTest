#ifndef FT_H
#define FT_H

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <string.h>

#define DEF_DICT "numbers.dict"
#define MAX_ENT 100
#define BUF_SIZE 1024

// dictionary struct
typedef	struct	s_dict
{
	char	*nums[MAX_ENT];
	char	*words[MAX_ENT];
	int		size;
}	t_dict;


// conversion helper structure
typedef struct s_conv
{
	char	*nb;
	int		pos;
	int		idx;
	char	*res;
	t_dict	*dict;
}	t_conv;


// these are used in ft_util.c for string and printing
void	ft_putchar(char	c);
char	*ft_strdup(char	*src);
void	ft_putstr(char *str);

// these are used in ft_rush02.c for dictionary reading, parsing and building our t_lists structures
int	parse_args(int ac, char **av, char **file, char **nb);
int	check_load(char **nb, char *file, t_dict *dict);
void	free_dict(t_dict *dict);
int	convert_print(char *nb, t_dict *dict);
char	*convert_number(char *nb, t_dict *dict);

#endif
