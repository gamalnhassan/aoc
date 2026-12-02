#include <stdio.h>
#include <stdlib.h>
#include <sys/fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#define MAX_VAL 999

#define SMALLER(count, val) (val > 0 ? (count <= val) : count)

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

  short nums[MAX_VAL + 1] = {0};

  char *c = buf;
  char *end = buf + len;
  while (c < end && *c != '\n') {
    short num = 0;
    while (*c >= '0' && *c <= '9') {
      num *= 10;
      num += *c++ - '0';
    }
    if (*c == '\n') {
      c++;
    }
    nums[num] += 1;
  }

  int top_3[3] = {0};
  int low_3[3] = {0};
  for (size_t i = 1; i <= MAX_VAL; i++) {
    short count = nums[i];
    if (count >= nums[top_3[0]]) {
      top_3[2] = top_3[1];
      top_3[1] = top_3[0];
      top_3[0] = i;
    } else if (count >= nums[top_3[1]]) {
      top_3[2] = top_3[1];
      top_3[1] = i;
    } else if (count >= nums[top_3[2]]) {
      top_3[2] = i;
    }
    if (count == 0)
      continue;
    if (SMALLER(count, nums[low_3[0]])) {
      low_3[2] = low_3[1];
      low_3[1] = low_3[0];
      low_3[0] = i;
    } else if (SMALLER(count, nums[low_3[1]])) {
      low_3[2] = low_3[1];
      low_3[1] = i;
    } else if (SMALLER(count, nums[low_3[2]])) {
      low_3[2] = i;
    }
  }
  clock_gettime(CLOCK_MONOTONIC, &t1);
  long ns =
      (long)(t1.tv_sec - t0.tv_sec) * 1000000000L + (t1.tv_nsec - t0.tv_nsec);
  fprintf(stderr, "%.3f\n", ns / 1000.0);

  printf("p1: %d\n", top_3[0] * top_3[1] * top_3[2]);
  printf("p2: %d\n", low_3[0] * low_3[1] * low_3[2]);
}
