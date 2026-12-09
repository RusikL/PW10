#include <stdio.h>
#include "stringfunc.h"
#include <stdlib.h>

int same_string(const char *a, const char *b)
{
	size_t i = 0;
	while (a[i] != '\0' && a[i] == b[i])
		i++;
	return a[i] == b[i];
}
static size_t string_length(const char *s)
{
	size_t i = 0;
	while (s[i] != '\0')
		i++;
	return i;
}
static void copy_string(char* dest, const char *src)
{
	size_t i = 0;
	while (src[i] != '\0')
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
}
static int contains_char(const char *s, char ch)
{
	size_t i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == ch)
			return 1;
		i++;
	}
	return 0;
}
/* Russian and Latin letters in KOI8-R */
static int is_letter(int c)
{
	return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= 192 && c <= 255) || c == 163 || c == 179;
}
static int is_digit(int c)
{
	return c >= '0' && c <= '9';
}
static int is_space(int c)
{
	return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}
static int is_word(int c)
{
	return is_letter(c) || is_digit(c);
}
/* Task 1: frequency in ascending KOI8-R code order */
int count_symbols(void)
{
	unsigned long count[256] = { 0 };
	int c;

	while ((c = getchar()) != EOF)
		count[c]++;
	if (ferror(stdin))
		return 1;

	for (int i = 0; i < 256; i++)
	{
		if (count[i] != 0)
		{
			if (i == '\n')
				printf("\\n");
			else if (i == '\t')
				printf("\\t");
			else if (i == '\r')
				printf("\\r");
			else
				putchar(i);
			printf("\t%lu\n", count[i]);
		}
	}
	return 0;
}
/* Task 2/2: count words of up to five characters */
int count_short_words(void)
{
	unsigned long count = 0;
	int length = 0;
	int c;
	
	while ((c = getchar()) != EOF)
	{
		if (is_word(c))
		{
			if (length < 6)
				length++;
		}
		else
		{
			if (length > 0 && length <= 5)
				count++;
			length = 0;
		}
	}
	if (length > 0 && length <= 5)
		count++;
	if (ferror(stdin))
		return 1;
	printf("%lu\n", count);
	return 0;
}
static char* read_word(int *c, int mode)
{
	size_t capacity = 16;
	size_t n = 0;
	char* word = malloc(capacity);
	if (word == NULL)
		return NULL;
	word[0] = '\0';
	while (*c != EOF && ((mode == 0 && is_word(*c)) || (mode == 1 && !is_space(*c))))
	{
		if (n == capacity - 1)
		{
			if (capacity > (size_t)-1 / 2)
			{
				free(word);
				return NULL;
			}
			char* new_word = malloc(capacity * 2);
			if (new_word == NULL)
			{
				free(word);
				return NULL;
			}
			copy_string(new_word, word);
			free(word);
			word = new_word;
			capacity *= 2;
		}
		word[n] = (char)*c;
			n++;
		word[n] = '\0';
		*c = getchar();
	}
	return word;
}
/* Task 3/6: find word containing a hyphen */
int find_hyphen_words(void)
{
	int c = getchar();
	while (c != EOF)
	{
		if (is_space(c))
			c = getchar();
		else
		{
			char *word = read_word(&c, 1);
			if (word == NULL)
				return 1;
			if (contains_char(word, '-'))
				puts(word);
			free(word);
		}
	}
	if (ferror(stdin))
		return 1;
	return 0;
}
/* Task 4/2: swap halves of each word */
int swap_halves(void)
{
	int c = getchar();
	while (c != EOF)
	{
		if (!is_word(c))
		{
			putchar(c);
			c = getchar();
		}
		else
		{
			char *word = read_word(&c, 0);
			if (word == NULL)
				return 1;
			size_t n = string_length(word);
			size_t middle = n / 2 + n % 2;
			for (size_t i = middle; i < n; i++)
				putchar((unsigned char)word[i]);

			for (size_t i = 0; i < middle; i++)
				putchar((unsigned char)word[i]);
			free(word);
		} 
	}
	if (ferror(stdin))
		return 1;
	return 0;
}
