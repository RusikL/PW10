/* ENCODING: KOI8-R */
#include <stdio.h>
#include "stringfunc.h"

int main(int argc, char *argv[])
{
	int result;
	if (argc != 2)
	{
		fprintf(stderr, "Usage: ./main route < input > output\n");
		return 2;
	}
	if (same_string(argv[1], "1"))
		result = count_symbols();

	else if (same_string(argv[1], "2/2"))
		result = count_short_words();

	else if (same_string(argv[1], "3/6"))
		result = find_hyphen_words();

	else if (same_string(argv[1], "4/2"))
		result = swap_halves();

	else
	{
		fprintf(stderr, "Invalid route\n");
		return 4;
	}
	if (result != 0)
		fprintf(stderr, "Input or memory error\n");
	return result;
}