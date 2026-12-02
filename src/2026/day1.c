#include <stdio.h>
#include <stdlib.h>

typedef struct {
	int number;
	int occurences;
} cases;

int main() {
	FILE *fptr;
	fptr = fopen("input/day1.txt", "r");
	if (fptr == NULL) {
		printf("The file is not opened.");
	}

	cases **c = NULL;
	int allocated = 0;
	int buf;

	while (fscanf(fptr, "%i", &buf) == 1) {

		int found = 0;

		for (int i = 0; i < allocated; i++) {

			if (c[i]->number == buf) {
				c[i]->occurences += 1;
				found = 1;
			}
		}

		if (!found) {
			cases **tmp = realloc(c, sizeof *c * (allocated + 1));
			if (!tmp) { /* handle error */
				return 1;
			}
			c = tmp;

			c[allocated] = malloc(sizeof(cases));
			c[allocated]->number = buf;
			c[allocated]->occurences = 1;
			allocated++;
		}
	}

	/*
	 * Part 1
	 */

	int previous1 = 0, previous2 = 0, previous3 = 0;
	int number1 = 0, number2 = 0, number3 = 0;

	for (int i = 0; i < allocated; i++) {
		int occ = c[i]->occurences;
		int num = c[i]->number;

		if (occ > previous1) {
			previous3 = previous2;
			number3 = number2;
			previous2 = previous1;
			number2 = number1;
			previous1 = occ;
			number1 = num;
		} else if (occ > previous2) {
			previous3 = previous2;
			number3 = number2;
			previous2 = occ;
			number2 = num;
		} else if (occ > previous3) {
			previous3 = occ;
			number3 = num;
		}
	}

	printf("Occ   Num\n");
	printf("%5i %5i\n", previous1, number1);
	printf("%5i %5i\n", previous2, number2);
	printf("%5i %5i\n", previous3, number3);

	printf("Result Biggest Occ = %i\n", number1 * number2 * number3);

	/*
	 * Part 2
	 */

	previous1 = 0, previous2 = 0, previous3 = 0;

	int j = 0;
	previous1 = c[j]->occurences;
	previous1 = c[j++]->occurences;
	previous1 = c[j += 2]->occurences;

	for (int i = 0; i < allocated; i++) {
		int occ = c[i]->occurences;
		int num = c[i]->number;

		if (occ < previous1) {
			previous3 = previous2;
			number3 = number2;
			previous2 = previous1;
			number2 = number1;
			previous1 = occ;
			number1 = num;
		} else if (occ < previous2) {
			previous3 = previous2;
			number3 = number2;
			previous2 = occ;
			number2 = num;
		} else if (occ < previous3) {
			previous3 = occ;
			number3 = num;
		}
	}

	printf("Occ   Num\n");
	printf("%5i %5i\n", previous1, number1);
	printf("%5i %5i\n", previous2, number2);
	printf("%5i %5i\n", previous3, number3);

	printf("Result Smallest Occ = %i\n", number1 * number2 * number3);

	return 0;
}
