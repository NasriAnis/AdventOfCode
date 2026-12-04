#include <stdio.h>
#include <stdlib.h>

#define COLS 142
#define LINES 142

int count = 0;
char buf[LINES][COLS];

struct cursor {
	int line, col;
};
struct cursor c;

int check_rec(int target_col, int diag) {

	printf("CHECK REC with TARGET COL %i ----------------\n", target_col);

	int length = target_col - c.col;
	int target_line = length + c.line;

	if (target_line >= LINES) {
		return 0;
	}

	int x = target_line + diag;
	int y = target_col - diag;

	if (y < 0) {
		return 0;
	}

	if (x >= LINES || y >= COLS) {
		return 0;
	}

	if (buf[x][y] != '#') {
		printf("Bottom right doesnt match %i %i\n", x, y);
		return 0;
	};
	printf("Bottom right %i %i\n", x, y);

	int z = x - diag;
	int w = y - length;

	if (z < 0 || w < 0) {
		return 0;
	}

	if (z >= LINES || w >= COLS) {
		return 0;
	}

	if (buf[z][w] != '#') {
		printf("Bottom left doesnt match %i %i\n", z, w);
		return 0;
	};
	printf("Bottom left %i %i\n", z, w);

	return 1;
}

void check_line(int target_line, int target_col, int diag) {

	// printf("CHECKING LINE %i COL %i\n", target_line, target_col);

	while (1) {
		if (target_col >= COLS) {
			break;
		}

		if (buf[target_line][target_col] != '#') {
			target_col++;
			continue;
		}

		if (check_rec(target_col, diag)) {
			count++;
		};
		target_col++;
	}
}

int main() {
	FILE *fptr;
	fptr = fopen("input/day3_test.txt", "r");
	if (fptr == NULL) {
		printf("The file is not opened.");
	}

	for (int line = 0; line < LINES; line++) {
		for (int col = 0; col < COLS; col++) {
			fscanf(fptr, "%c", &buf[line][col]);
		}
	}

	for (int line = 0; line < LINES; line++) {
		for (int col = 0; col < COLS; col++) {
			printf("%c", buf[line][col]);
		}
	}
	printf("\n");

	for (int line = 0; line < LINES; line++) {
		for (int col = 0; col < COLS; col++) {

			if (buf[line][col] != '#') {
				continue;
			}

			int target_col = col + 1;
			int target_line = line;
			int diag = 0;
			c.line = line;
			c.col = col;

			printf("ENTER WHILE\n");

			while (1) {
				check_line(target_line, target_col, diag);

				target_line++;
				diag++;

				if (target_line >= LINES) {
					break;
				}
			}
		}
	}

	printf("%i\n", count);
}