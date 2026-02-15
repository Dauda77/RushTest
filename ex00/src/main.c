#include "ft.h"

int main(int argc, char **argv)
{
    char *file;
    char *nb;
    t_dict  dict;
    

    if (!parse_args(argc, argv, &file, &nb))
		return (1);
	if (!check_load(&nb, file, &dict))
		return (1);
	if (!convert_print(nb, &dict))
		return (1);
	free_dict(&dict);
	return (0);
}