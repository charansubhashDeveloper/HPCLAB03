#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 2048
#define HEIGHT 2048
static unsigned char image[HEIGHT][WIDTH], edges[HEIGHT][WIDTH];
typedef struct { int first_row; int last_row; } worker_data;

static void *detect_edges(void *argument) {
	worker_data *data = argument;
	for (int row = data->first_row; row < data->last_row; ++row)
		for (int column = 1; column < WIDTH - 1; ++column) {
			int horizontal = -image[row - 1][column - 1] + image[row - 1][column + 1]
						   - 2 * image[row][column - 1] + 2 * image[row][column + 1]
						   - image[row + 1][column - 1] + image[row + 1][column + 1];
			int vertical = -image[row - 1][column - 1] - 2 * image[row - 1][column]
						 - image[row - 1][column + 1] + image[row + 1][column - 1]
						 + 2 * image[row + 1][column] + image[row + 1][column + 1];
			int magnitude = abs(horizontal) + abs(vertical);
			edges[row][column] = magnitude > 255 ? 255 : (unsigned char)magnitude;
		}
	return NULL;
}

int main(int argc, char **argv) {
	int thread_count = argc > 1 ? atoi(argv[1]) : 4;
	if (thread_count <= 0 || thread_count > HEIGHT - 2) return 1;
	for (int row = 0; row < HEIGHT; ++row)
		for (int column = 0; column < WIDTH; ++column)
			image[row][column] = (unsigned char)((row + column) % 256);

	pthread_t *threads = malloc((size_t)thread_count * sizeof(*threads));
	worker_data *workers = malloc((size_t)thread_count * sizeof(*workers));
	int rows = HEIGHT - 2, base = rows / thread_count, remainder = rows % thread_count, next = 1;
	struct timespec start, end;
	clock_gettime(CLOCK_MONOTONIC, &start);
	for (int i = 0; i < thread_count; ++i) {
		int count = base + (i < remainder);
		workers[i] = (worker_data){next, next + count};
		next += count;
		pthread_create(&threads[i], NULL, detect_edges, &workers[i]);
	}
	for (int i = 0; i < thread_count; ++i) pthread_join(threads[i], NULL);
	clock_gettime(CLOCK_MONOTONIC, &end);
	double elapsed = (end.tv_sec - start.tv_sec) +
			(end.tv_nsec - start.tv_nsec) / 1e9;
	printf("image=%dx%d threads=%d time=%.6f checksum=%u\n", WIDTH, HEIGHT, thread_count, elapsed, edges[HEIGHT / 2][WIDTH / 2]);
	free(workers);
	free(threads);
	return 0;
}
