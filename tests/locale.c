#include <locale.h>
#include <string.h>
#include <limits.h>

int main(void)
{
	char buf[2] = { 'C', 0 };
	char *r;
	struct lconv *l;

	r = setlocale(LC_ALL, NULL);      if (!r || strcmp(r, "C"))  return 1;
	r = setlocale(LC_ALL, "C");       if (!r || strcmp(r, "C"))  return 2;
	r = setlocale(LC_ALL, "");        if (!r || strcmp(r, "C"))  return 3;
	r = setlocale(LC_ALL, "POSIX");   if (!r || strcmp(r, "C"))  return 4;
	r = setlocale(LC_ALL, buf);       if (!r || strcmp(r, "C"))  return 5;
	r = setlocale(LC_CTYPE, NULL);    if (!r || strcmp(r, "C"))  return 6;
	r = setlocale(LC_ALL, "pt_BR");   if (r != NULL)             return 7;
	r = setlocale(LC_ALL, "c");       if (r != NULL)             return 8;
	r = setlocale(LC_ALL, "C ");      if (r != NULL)             return 9;
	r = setlocale(-1, "C");           if (r != NULL)             return 10;
	r = setlocale(LC_ALL + 1, "C");   if (r != NULL)             return 11;

	l = localeconv();
	if (l == NULL)                                   return 12;
	if (l != localeconv())                           return 13;
	if (strcmp(l->decimal_point, ".") != 0)          return 14;
	if (strcmp(l->thousands_sep, "") != 0)           return 15;
	if (strcmp(l->grouping, "") != 0)                return 16;
	if (strcmp(l->mon_decimal_point, "") != 0)       return 17;
	if (strcmp(l->mon_thousands_sep, "") != 0)       return 18;
	if (strcmp(l->mon_grouping, "") != 0)            return 19;
	if (strcmp(l->positive_sign, "") != 0)           return 20;
	if (strcmp(l->negative_sign, "") != 0)           return 21;
	if (strcmp(l->currency_symbol, "") != 0)         return 22;
	if (strcmp(l->int_curr_symbol, "") != 0)         return 23;
	if (l->frac_digits != CHAR_MAX)                  return 24;
	if (l->p_cs_precedes != CHAR_MAX)                return 25;
	if (l->n_cs_precedes != CHAR_MAX)                return 26;
	if (l->p_sep_by_space != CHAR_MAX)               return 27;
	if (l->n_sep_by_space != CHAR_MAX)               return 28;
	if (l->p_sign_posn != CHAR_MAX)                  return 29;
	if (l->n_sign_posn != CHAR_MAX)                  return 30;
	if (l->int_frac_digits != CHAR_MAX)              return 31;
	if (l->int_p_cs_precedes != CHAR_MAX)            return 32;
	if (l->int_n_cs_precedes != CHAR_MAX)            return 33;
	if (l->int_p_sep_by_space != CHAR_MAX)           return 34;
	if (l->int_n_sep_by_space != CHAR_MAX)           return 35;
	if (l->int_p_sign_posn != CHAR_MAX)              return 36;
	if (l->int_n_sign_posn != CHAR_MAX)              return 37;
	return 0;
}