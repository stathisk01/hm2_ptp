#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ypologizei kai epistrefei ton sma
double calculate_sma(double *values, int size, int window) {
	double sum = 0.0;

    // athroizw tis teleytaies times
	for (int i = size - window; i < size; i++) {
		sum += values[i];
	}

    // kai diairw me to window (plithos teleytaiwn timwn)
    // gia na parw ton meso oro
	return sum / window;
}

int main(int argc, char *argv[]) {
	int window_size = 50;
	char *file_name = argv[1];

	// einai swsto to syntaktiko gia 4 args?
	if (argc == 4 && strcmp(argv[2], "--window") == 0) {
		window_size = atoi(argv[3]);

		if (window_size == 0 && strlen(argv[3]) != 1) {
			fprintf(stderr, "Failed to allocate window memory");
			return 1;
		}

	} else if (argc != 2) {
		// alliws an den exw dyo args einai lathos
		fprintf(stderr,
				"Usage: ./future <filename> [--window N (default: 50)]\n");
		return 1;
	}

	// poly mikro window_size -> abort!
	if (window_size < 1) {
		fprintf(stderr, "Window too small!\n");
		return 1;
	}

	// anoigw arxeio
	FILE *f = fopen(file_name, "r");

	// apothikeyw times ston values
	double values[1024];
	int count = 0;

	// diavazw to arxeio
	while (fscanf(f, "%lf", &values[count]) != EOF) {
		count++;
		// an kseperasw ta 1024 tote abort!
		if (count > 1024) {
			fprintf(stderr, "Exceeded maximum allowed data points.\n");
			fclose(f);
			return 1;
		}
	}
    fclose(f);

	// an to windows size einai megalytero apto count tote abort!
	if (window_size > count) {
		fprintf(stderr, "Window too large!\n");
		return 1;
	}

    // ypologizw ton sma
	double sma = calculate_sma(values, count, window_size);
	printf("%.2f\n", sma);

}
