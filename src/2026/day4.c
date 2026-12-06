#include <stdio.h>
#include <string.h>

int count = 0;

struct slot {
	char c[50];
	int size;
};

int num_dif_letter(char buf[], int size) {
	char first = 0;
	for (int i = 0; i < size; i++) {
		if (buf[i] == '?')
			continue;
		if (first == 0)
			first = buf[i];
		else if (buf[i] != first)
			return 1;
	}
	return 0;
}

int main() {
	FILE *fptr;
	fptr = fopen("input/day4.txt", "r");
	if (fptr == NULL) {
		printf("The file is not opened.");
	}

	char buf[50];

	while (fgets(buf, sizeof(buf), fptr)) {

		int num_char = strcspn(buf, "\n");

		for (int p = 1;; p++) {

			int bigest_slot = p;
			struct slot stable[bigest_slot];
			memset(stable, 0, sizeof(stable));

			for (int i = 0; i < num_char; i++) {
				int k = stable[i % p].size;
				stable[i % p].c[k] = buf[i];
				stable[i % p].size++;
			}

			int error = 0;
			for (int pi = 0; pi < bigest_slot; pi++) {
				if (num_dif_letter(stable[pi].c, stable[pi].size) != 0) {
					error = 1;
					break;
				}
			}
			if (error == 0) {
				count += p;
				break;
			}
		}
		printf("Count is %i\n", count);
	}
}
