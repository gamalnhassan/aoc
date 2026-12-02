#include <stdio.h>
#include <stdlib.h>
#include <sys/_types/_ssize_t.h>
#include <sys/fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#define COLORS 6
#define DISTANCE(next, curr) ((next - curr + COLORS) % COLORS) ?: COLORS

struct timespec t0, t1;

int main(int argc, char **argv) {
  clock_gettime(CLOCK_MONOTONIC, &t0);
  int fd;
  char *buf;
  size_t len = 0;

  if (argc < 2) {
    printf("No input provided");
    exit(EXIT_FAILURE);
  }

  if ((fd = open(argv[1], O_RDONLY)) < 0) {
    printf("Couldn't open input %s", argv[1]);
    exit(EXIT_FAILURE);
  }

  struct stat st;
  if (fstat(fd, &st) < 0) {
    printf("Couldn't stat input %s", argv[1]);
    exit(EXIT_FAILURE);
  }

  if (!(buf = malloc(st.st_size))) {
    printf("Malloc Error");
    exit(EXIT_FAILURE);
  }

  if ((len = read(fd, buf, st.st_size)) < 0) {
    printf("Read Error");
    exit(EXIT_FAILURE);
  }

  char *c = buf;
  char *end = buf + len;
  int distance = 0;
  int next, curr = 0;
  int colors[COLORS] = {0};
  while (c < end) {
    char valid = 1;
    switch (*c++) {
    case 'r':
      next = 0;
      break;
    case 'o':
      next = 1;
      break;
    case 'y':
      next = 2;
      break;
    case 'g':
      next = 3;
      break;
    case 'b':
      next = 4;
      break;
    case 'v':
      next = 5;
      break;
    default:
      valid = 0;
    }
    if (!valid)
      break;
    distance += DISTANCE(next, curr);
    curr = next;
    colors[curr] += 1;
  }

  int rdistance = 0;
  curr = 0;
  for (size_t i = 0; i < COLORS; i++) {
    next = (COLORS - i) % COLORS;
    if (colors[next] == 0) {
      continue;
    }
    rdistance += DISTANCE(next, curr);
    if (colors[next] > 1) {
      rdistance += COLORS * (colors[next] - 1);
    }
    curr = next;
  }

  clock_gettime(CLOCK_MONOTONIC, &t1);
  long ns =
      (long)(t1.tv_sec - t0.tv_sec) * 1000000000L + (t1.tv_nsec - t0.tv_nsec);
  fprintf(stderr, "%.3f\n", ns / 1000.0);

  printf("p1: %d\n", distance);
  printf("p2: %d\n", rdistance);
}
