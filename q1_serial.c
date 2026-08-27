#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char **argv) {
	long long points = argc > 1 ? atoll(argv[1]) : 10000000LL;
	unsigned long long inside = 0;
	unsigned int seed = 123456789u;
	struct timespec start, end;
	clock_gettime(CLOCK_MONOTONIC, &start);

	for (long long i = 0; i < points; ++i) {
		double x = (double)rand_r(&seed) / (double)RAND_MAX;
		double y = (double)rand_r(&seed) / (double)RAND_MAX;
		if (x * x + y * y <= 1.0) {
			++inside;
		}
	}

	clock_gettime(CLOCK_MONOTONIC, &end);
	double elapsed = (end.tv_sec - start.tv_sec) +
			(end.tv_nsec - start.tv_nsec) / 1e9;
	printf("pi=%.10f points=%lld time=%.6f\n", 4.0 * inside / points, points, elapsed);
	return 0;
}
