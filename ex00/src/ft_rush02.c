#include "ft.h"

char	*true_keys[] = {
	"0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
	"10", "11", "12", "13", "14", "15", "16", "17", "18", "19",
	"20", "30", "40", "50", "60", "70", "80", "90",
	"100", "1000", "1000000", "1000000000",
	NULL
};

typedef struct s_dict
{
	char	*nums[MAX_ENT];
	char	*words[MAX_ENT];
	int		size;
}	t_dict;

typedef struct s_buffer
{
	char	line[256];
	int		j;
	t_dict	*dict;
}	t_buffer;

typedef struct s_conv
{
	char	*nb;
	int		pos;
	int		idx;
	char	*res;
	t_dict	*dict;
}	t_conv;

int	ft_strlen(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strdup(char *s)
{
	int		i;
	char	*new;

	new = malloc(ft_strlen(s) + 1);
	if (!new)
		return (NULL);
	i = 0;
	while (s[i])
	{
		new[i] = s[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return (s1[i] - s2[i]);
}

void	ft_putstr(char *s)
{
	while (*s)
		write(1, s++, 1);
}

void	ft_puterr(char *s)
{
	while (*s)
		write(2, s++, 1);
}

int	is_number(char *s)
{
	if (!s || !*s)
		return (0);
	while (*s)
	{
		if (*s < '0' || *s > '9')
			return (0);
		s++;
	}
	return (1);
}

char	*trim_left(char *s)
{
	while (*s == ' ' || *s == '\t')
		s++;
	return (s);
}

void	trim_right(char *s)
{
	int	len;

	len = ft_strlen(s);
	while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t'))
	{
		s[len - 1] = '\0';
		len--;
	}
}

int	is_digit_string(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	add_entry(char *line, t_dict *dict)
{
	int		i;
	char	*colon;
	char	*nb;
	char	*word;

	i = 0;
	while (line[i] && line[i] != ':')
		i++;
	if (line[i] != ':')
		return (0);
	colon = line + i;
	*colon = '\0';
	nb = trim_left(line);
	word = trim_left(colon + 1);
	trim_right(nb);
	trim_right(word);
	if (!is_digit_string(nb))
		return (0);
	dict->nums[dict->size] = ft_strdup(nb);
	dict->words[dict->size] = ft_strdup(word);
	if (!dict->nums[dict->size] || !dict->words[dict->size])
		return (0);
	dict->size++;
	return (1);
}

int	process_line(char *line, t_dict *dict)
{
	if (line[0] == '\0' || line[0] == '\n')
		return (1);
	return (add_entry(line, dict));
}

int	read_buffer(char *buf, int rd, t_buffer *bs)
{
	int	i;

	i = -1;
	while (++i < rd)
	{
		if (buf[i] == '\n')
		{
			bs->line[bs->j] = '\0';
			if (!process_line(bs->line, bs->dict))
				return (0);
			bs->j = 0;
		}
		else
		{
			bs->line[bs->j] = buf[i];
			if (++bs->j >= 255)
				return (0);
		}
	}
	return (1);
}

int	read_dict_file(int fd, t_dict *dict)
{
	char		buf[BUF_SIZE];
	t_buffer	bs;
	int			rd;

	bs.j = 0;
	bs.dict = dict;
	rd = read(fd, buf, BUF_SIZE);
	while (rd > 0)
	{
		if (!read_buffer(buf, rd, &bs))
			return (0);
		rd = read(fd, buf, BUF_SIZE);
	}
	if (bs.j > 0)
	{
		bs.line[bs.j] = '\0';
		if (!process_line(bs.line, dict))
			return (0);
	}
	return (1);
}

int	key_exists(char *key, t_dict *dict)
{
	int	i;

	i = 0;
	while (i < dict->size)
	{
		if (ft_strcmp(dict->nums[i], key) == 0)
			return (1);
		i++;
	}
	return (0);
}

int	check_required_keys(t_dict *dict)
{
	int	i;

	i = 0;
	while (true_keys[i])
	{
		if (!key_exists(true_keys[i], dict))
			return (0);
		i++;
	}
	return (1);
}

int	load_dict(char *file, t_dict *dict)
{
	int	fd;

	dict->size = 0;
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (0);
	if (!read_dict_file(fd, dict))
	{
		close(fd);
		return (0);
	}
	close(fd);
	if (!check_required_keys(dict))
		return (0);
	return (1);
}

void	free_dict(t_dict *dict)
{
	int	i;

	i = 0;
	while (i < dict->size)
	{
		free(dict->nums[i]);
		free(dict->words[i]);
		i++;
	}
}

char	*find_word(char *nb, t_dict *dict)
{
	int	i;

	i = 0;
	while (i < dict->size)
	{
		if (ft_strcmp(dict->nums[i], nb) == 0)
			return (dict->words[i]);
		i++;
	}
	return (NULL);
}

char	*append_word(char *res, char *word)
{
	int		i;
	int		j;
	char	*new;

	if (!res)
		return (ft_strdup(word));
	new = malloc(ft_strlen(res) + ft_strlen(word) + 2);
	if (!new)
		return (NULL);
	i = -1;
	while (res[++i])
		new[i] = res[i];
	new[i] = ' ';
	j = -1;
	while (word[++j])
		new[i + 1 + j] = word[j];
	new[i + 1 + j] = '\0';
	free(res);
	return (new);
}

char	*conv_unit(char c, t_dict *dict)
{
	char	str[2];

	str[0] = c;
	str[1] = '\0';
	return (ft_strdup(find_word(str, dict)));
}

char	*conv_ten(char *nb, t_dict *dict)
{
	char	tens[3];

	tens[0] = nb[0];
	tens[1] = nb[1];
	tens[2] = '\0';
	return (ft_strdup(find_word(tens, dict)));
}

char	*conv_tensplus(char *nb, t_dict *dict)
{
	char	*res;
	char	tens[3];
	char	ones[2];

	res = NULL;
	if (nb[0] == '1')
		return (conv_ten(nb, dict));
	if (nb[0] != '0')
	{
		tens[0] = nb[0];
		tens[1] = '0';
		tens[2] = '\0';
		res = append_word(res, find_word(tens, dict));
	}
	if (nb[1] != '0')
	{
		ones[0] = nb[1];
		ones[1] = '\0';
		res = append_word(res, find_word(ones, dict));
	}
	return (res);
}

char	*do_hundreds(char *nb, t_dict *dict, char *res)
{
	char	h[2];

	h[0] = nb[0];
	h[1] = '\0';
	res = append_word(res, find_word(h, dict));
	res = append_word(res, find_word("100", dict));
	return (res);
}

char	*do_rest_zero(char *rest, t_dict *dict, char *res)
{
	char	ones[2];

	ones[0] = rest[1];
	ones[1] = '\0';
	res = append_word(res, find_word(ones, dict));
	return (res);
}

char	*do_rest_nonzero(char *rest, t_dict *dict, char *res)
{
	char	*sub;

	sub = conv_tensplus(rest, dict);
	res = append_word(res, sub);
	free(sub);
	return (res);
}

char	*convert_hundreds(char *nb, t_dict *dict)
{
	char	*res;
	char	rest[3];

	res = NULL;
	if (nb[0] != '0')
		res = do_hundreds(nb, dict, res);
	if (nb[1] != '0' || nb[2] != '0')
	{
		rest[0] = nb[1];
		rest[1] = nb[2];
		rest[2] = '\0';
		if (rest[0] == '0')
			res = do_rest_zero(rest, dict, res);
		else
			res = do_rest_nonzero(rest, dict, res);
	}
	return (res);
}

char	*get_pow1000(int idx)
{
	char	*mag[7];

	mag[0] = "1000";
	mag[1] = "1000000";
	mag[2] = "1000000000";
	mag[3] = "1000000000000";
	mag[4] = "1000000000000000";
	mag[5] = "1000000000000000000";
	mag[6] = NULL;
	if (idx < 1 || idx > 6)
		return (NULL);
	return (mag[idx - 1]);
}

char	*add_pow1000(char *res, int idx, t_dict *dict)
{
	char	*mag;

	mag = get_pow1000(idx);
	if (!mag)
		return (res);
	if (idx > 0 && ft_strcmp(res, "0") != 0)
		res = append_word(res, find_word(mag, dict));
	return (res);
}

void	process_chunk_3(char *nb, int *pos, char *chunk)
{
	chunk[0] = nb[*pos - 3];
	chunk[1] = nb[*pos - 2];
	chunk[2] = nb[*pos - 1];
	chunk[3] = '\0';
	*pos -= 3;
}

void	process_chunk_2(char *nb, int *pos, char *chunk)
{
	chunk[0] = nb[*pos - 2];
	chunk[1] = nb[*pos - 1];
	chunk[2] = '\0';
	*pos -= 2;
}

void	process_chunk_1(char *nb, int *pos, char *chunk)
{
	chunk[0] = nb[*pos - 1];
	chunk[1] = '\0';
	*pos -= 1;
}

char	*process_chunk(t_conv *c, int len)
{
	char	chunk[4];

	if (len == 3)
	{
		process_chunk_3(c->nb, &c->pos, chunk);
		return (convert_hundreds(chunk, c->dict));
	}
	if (len == 2)
	{
		process_chunk_2(c->nb, &c->pos, chunk);
		return (conv_tensplus(chunk, c->dict));
	}
	process_chunk_1(c->nb, &c->pos, chunk);
	return (conv_unit(chunk[0], c->dict));
}

int	is_zero_chunk(char *nb, int pos, int len)
{
	int	i;

	i = 0;
	while (i < len)
	{
		if (nb[pos - len + i] != '0')
			return (0);
		i++;
	}
	return (1);
}

void	convert_loop(t_conv *c)
{
	int		len;
	char	*tmp;

	while (c->pos > 0)
	{
		if (c->pos >= 3)
			len = 3;
		else
			len = c->pos;
		tmp = process_chunk(c, len);
		if (c->idx > 0 && !is_zero_chunk(c->nb, c->pos + len, len))
			tmp = add_pow1000(tmp, c->idx, c->dict);
		if (c->res)
		{
			c->res = append_word(tmp, c->res);
			free(tmp);
		}
		else
			c->res = tmp;
		c->idx++;
	}
}

char	*convert_number(char *nb, t_dict *dict)
{
	t_conv	c;

	if (ft_strcmp(nb, "0") == 0)
		return (ft_strdup(find_word("0", dict)));
	c.nb = nb;
	c.pos = ft_strlen(nb);
	c.idx = 0;
	c.res = NULL;
	c.dict = dict;
	convert_loop(&c);
	return (c.res);
}

int	parse_args(int ac, char **av, char **file, char **nb)
{
	if (ac == 2)
	{
		*file = DEF_DICT;
		*nb = av[1];
		return (1);
	}
	if (ac == 3)
	{
		*file = av[1];
		*nb = av[2];
		return (1);
	}
	ft_puterr("Error\n");
	return (0);
}

char	*skip_zeros(char *nb)
{
	while (*nb == '0' && *(nb + 1) != '\0')
		nb++;
	return (nb);
}

int	check_load(char **nb, char *file, t_dict *dict)
{
	if (!is_number(*nb))
	{
		ft_puterr("Error\n");
		return (0);
	}
	*nb = skip_zeros(*nb);
	if (!load_dict(file, dict))
	{
		ft_puterr("Dict Error\n");
		return (0);
	}
	return (1);
}

int	convert_print(char *nb, t_dict *dict)
{
	char	*res;

	res = convert_number(nb, dict);
	if (!res)
	{
		ft_puterr("Dict Error\n");
		free_dict(dict);
		return (0);
	}
	ft_putstr(res);
	ft_putstr("\n");
	free(res);
	return (1);
}