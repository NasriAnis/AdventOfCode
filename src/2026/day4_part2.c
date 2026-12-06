#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int count = 0;

struct slot {
	char c[1000];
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
	fptr = fopen("input/day4_part2.txt", "r");
	if (fptr == NULL) {
		printf("The file is not opened.");
	}

	char buf;
	int size = 0;
	char *longbuf = (char *)malloc(size);
	int i = 0;
	while ((buf = fgetc(fptr)) != EOF) {
		if (buf == '\n') {
			continue;
		}
		size = size + sizeof(char);
		longbuf = realloc(longbuf, size);
		longbuf[i] = buf;
		i++;
	}
	size = size + sizeof(char);
	longbuf = realloc(longbuf, size);
	longbuf[i] = '\n';
	i++;

	int num_char = strcspn(longbuf, "\n");

	for (int p = 1;; p++) {

		struct slot stable[p];
		memset(stable, 0, sizeof(stable));

		for (int i = 0; i < num_char; i++) {
			int k = stable[i % p].size;
			stable[i % p].c[k] = longbuf[i];
			stable[i % p].size++;
		}

		int error = 0;
		for (int pi = 0; pi < p; pi++) {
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
