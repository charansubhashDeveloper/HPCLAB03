#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 2048
#define HEIGHT 2048

static unsigned char image[HEIGHT][WIDTH];
static unsigned char edges[HEIGHT][WIDTH];

int main(void) {
	for (int row = 0; row < HEIGHT; ++row)
		for (int column = 0; column < WIDTH; ++column)
			image[row][column] = (unsigned char)((row + column) % 256);

	struct timespec start, end;
	clock_gettime(CLOCK_MONOTONIC, &start);
	for (int row = 1; row < HEIGHT - 1; ++row) {
		for (int column = 1; column < WIDTH - 1; ++column) {
			int horizontal = -image[row - 1][column - 1] + image[row - 1][column + 1]
						   - 2 * image[row][column - 1] + 2 * image[row][column + 1]
						   - image[row + 1][column - 1] + image[row + 1][column + 1];
			int vertical = -image[row - 1][column - 1] - 2 * image[row - 1][column]
						 - image[row - 1][column + 1] + image[row + 1][column - 1]
						 + 2 * image[row + 1][column] + image[row + 1][column + 1];
			edges[row][column] = abs(horizontal) + abs(vertical) > 255 ? 255 : (unsigned char)(abs(horizontal) + abs(vertical));
		}
	}
	clock_gettime(CLOCK_MONOTONIC, &end);
	double elapsed = (end.tv_sec - start.tv_sec) +
			(end.tv_nsec - start.tv_nsec) / 1e9;
	printf("image=%dx%d time=%.6f checksum=%u\n", WIDTH, HEIGHT, elapsed, edges[HEIGHT / 2][WIDTH / 2]);
	return 0;
}
