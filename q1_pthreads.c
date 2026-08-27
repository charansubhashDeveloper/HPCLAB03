#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
	long long points;
	unsigned long long inside;
	unsigned int seed;
} worker_data;

static void *count_points(void *argument) {
	worker_data *data = argument;
	data->inside = 0;
	for (long long i = 0; i < data->points; ++i) {
		double x = (double)rand_r(&data->seed) / (double)RAND_MAX;
		double y = (double)rand_r(&data->seed) / (double)RAND_MAX;
		if (x * x + y * y <= 1.0) {
			++data->inside;
		}
	}
	return NULL;
}

int main(int argc, char **argv) {
	long long points = argc > 1 ? atoll(argv[1]) : 10000000LL;
	int thread_count = argc > 2 ? atoi(argv[2]) : 4;
	if (points <= 0 || thread_count <= 0) return 1;

	pthread_t *threads = malloc((size_t)thread_count * sizeof(*threads));
	worker_data *workers = calloc((size_t)thread_count, sizeof(*workers));
	long long base = points / thread_count;
	long long remainder = points % thread_count;
	struct timespec start, end;
	clock_gettime(CLOCK_MONOTONIC, &start);

	for (int i = 0; i < thread_count; ++i) {
		workers[i].points = base + (i < remainder);
		workers[i].seed = 123456789u + (unsigned int)i;
		pthread_create(&threads[i], NULL, count_points, &workers[i]);
	}
	unsigned long long inside = 0;
	for (int i = 0; i < thread_count; ++i) {
		pthread_join(threads[i], NULL);
		inside += workers[i].inside;
	}

	clock_gettime(CLOCK_MONOTONIC, &end);
	double elapsed = (end.tv_sec - start.tv_sec) +
			(end.tv_nsec - start.tv_nsec) / 1e9;
	printf("pi=%.10f points=%lld threads=%d time=%.6f\n", 4.0 * inside / points,
		   points, thread_count, elapsed);
	free(workers);
	free(threads);
	return 0;
}
