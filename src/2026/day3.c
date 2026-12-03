#include <stdio.h>
#include <stdlib.h>

#define COLS 142
#define LINES 142

int main() {
	FILE *fptr;
	fptr = fopen("input/day3_test.txt", "r");
	if (fptr == NULL) {
		printf("The file is not opened.");
	}

	char buf[LINES][COLS];
	char tmp;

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

	int count = 0;

	for (int line = 0; line < LINES; line++) {
		for (int col = 0; col < COLS; col++) {

			if (buf[line][col] != '#') {
				continue;
			}

			int diagonal_line = line + 1;
			int diagonal_col = col + 1;

			while (1) {
				if (diagonal_col >= COLS || diagonal_line >= LINES) {
					break;
				}

				if (buf[diagonal_line][diagonal_col] != '#') {
					diagonal_col++;
					diagonal_line++;
					continue;
				}

				if (buf[line][diagonal_col] != '#') {
					diagonal_col++;
					diagonal_line++;
					continue;
				};

				if (buf[diagonal_line][col] != '#') {
					diagonal_col++;
					diagonal_line++;
					continue;
				};

				count++;
				printf("--------------------\n");
				printf("%i %i x %i %i x %i %i x %i %i\n", line, col, line, diagonal_col, diagonal_line, col, diagonal_line, diagonal_col);

				diagonal_col++;
				diagonal_line++;
			}
		}
	}

	printf("%i\n", count);
}
