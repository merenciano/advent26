/* 
 * ADVENT OF CODE 2026 - DAY 5 (Fancy Microwave)
 * Lucas Merenciano Martinez
 */

enum {
	BTN_APPEND = 0,
	BTN_MUL,
	BTN_DIV,
	BTN_REPLACE,
	BTN_OCTAL,
	BTN_BKSP,

	MAX_BUTTONS = 128  /* MAXIMUM SUPPORTED INPUT BUTTONS */ 
};

typedef struct {
	char type;  /* enum BTN_... */
	char arg1;
	char arg2;
} button_t;

static button_t g_buttons[MAX_BUTTONS];
static int      g_button_count;

static inline void parse_input(const char *input)
{
	for (const char *it = input; *it && g_button_count < MAX_BUTTONS; ++it) {
		if (*it == '[') {
			switch (*++it) {
				case '*': 
					if (it[1] > '1') {
						g_buttons[g_button_count++] = (button_t){ BTN_MUL, it[1] - '0', 0 };
					}
					break;

				case '/':
					if (it[1] > '1') {
						g_buttons[g_button_count++] = (button_t){ BTN_DIV, it[1] - '0', 0 };
					}
					break;

				case 'o':
					g_buttons[g_button_count++] = (button_t){ BTN_OCTAL, 0, 0 };
					break;

				case 'b':
					g_buttons[g_button_count++] = (button_t){ BTN_BKSP, 0, 0 };
					break;

				default:
					if (it[1] == ']') {
						g_buttons[g_button_count++] = (button_t){ BTN_APPEND, it[0] - '0', 0 };
					} else if (it[0] != it[3]) {
						g_buttons[g_button_count++] = (button_t){ BTN_REPLACE, it[0] - '0', it[3] - '0' };
					}
					break;

			}
		}
	}
}

static inline int replace(int curr, int from, int to)
{
	int res = 0;
	for (int i = 1; curr; i *= 10, curr /= 10) {
		int digit = curr % 10;
		if (digit == from) {
			digit = to;
		}
		res += digit * i;
	}
	return res;
}

static inline int octal(int curr)
{
	int res = 0;
	for (int i = 1; curr; i *= 10, curr /= 8) {
		int digit = curr % 8;
		res += digit * i;
	}
	return res;
}

/* fast single digit specializations */
static inline int replace_sds(int curr, int from, int to)
{
	return curr == from ? to : curr;
}

static inline int octal_sds(int curr)
{
	return curr == 8 ? 10 : curr == 9 ? 11 : curr;
}

static inline int dispatch(int v, button_t btn)
{
	switch(btn.type) {
		case BTN_APPEND: 
			return v < 1000 ? v * 10 + btn.arg1 : v;
		case BTN_MUL: 
			return v * btn.arg1 > 9999 ? v : v * btn.arg1;
		case BTN_DIV:
			return v / btn.arg1;
		case BTN_REPLACE:
			return v < 10 ? replace_sds(v, btn.arg1, btn.arg2) : replace(v, btn.arg1, btn.arg2);
		case BTN_OCTAL:
			return v < 10 ? octal_sds(v) : v > 07777 ? v : octal(v);
		case BTN_BKSP: 
			return v / 10;
		default: return 0;
	}
}

static void button_loop(unsigned short *res, int curr, int remaining_depth)
{
	if (!remaining_depth) {
		return;
	}

	for (int i = 0; i < g_button_count; ++i) {
		int v = dispatch(curr, g_buttons[i]);
		if (v != res[v]) {
			res[v] = (unsigned short)v;
			button_loop(res, v, remaining_depth - 1);
		}
	}
}

unsigned long long aoc_solver_day5(const char *input, int part2)
{
	parse_input(input);

	static unsigned short results[10000];
	button_loop(results, 0, part2 ? -1 : 3);

	unsigned long long sum = 0;
	for (int i = 1; i < 10000; ++i) {
		sum += results[i];
	}

	return sum;
}

#include <stdio.h>
int main(int argc, char **argv)
{
	printf("%llu\n", aoc_solver_day5(argv[1], 1));
	return 0;
}

