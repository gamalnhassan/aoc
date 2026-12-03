#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/_types/_ssize_t.h>
#include <sys/fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#define N 256
#define NN N *N

struct timespec t0, t1;

int main(int argc, char **argv) {
  clock_gettime(CLOCK_MONOTONIC, &t0);
  int fd;
  char buf[NN];
  size_t len = 0;

  if (argc < 2) {
    printf("No input provided");
    exit(EXIT_FAILURE);
  }

  if ((fd = open(argv[1], O_RDONLY)) < 0) {
    printf("Couldn't open input %s", argv[1]);
    exit(EXIT_FAILURE);
  }

  if ((len = read(fd, buf, NN)) < 0) {
    printf("Read Error");
    exit(EXIT_FAILURE);
  }

  char *c = buf;
  char *end = buf + len;
  int trees[N][N] = {0};
  int dist_x[N][N]; // distance to prev tree, negative = no prev tree
  int dist_y[N][N]; // distance to prev tree, negative = no prev tree
  int col = 0;
  size_t row = 0;
  int last_tree = INT_MIN;
  while (c < end) {
    if (*c == '\n') {
      row++;
      c++;
      col = 0;
      last_tree = INT_MIN;
      continue;
    }
    dist_x[row][col] = ++last_tree;
    if (row > 0) {
      if (trees[row - 1][col]) {
        dist_y[row][col] = 1;
      } else {
        dist_y[row][col] = dist_y[row - 1][col] + 1;
      }
    } else {
      dist_y[row][col] = INT_MIN;
    }
    if (*c == '#') {
      trees[row][col] = 1;
      last_tree = 0;
    }
    col++;
    c++;
  }

  int count = 0;
  for (size_t i = 0; i < row; i++) {
    for (size_t j = row; j > 0; j--) {
      if (trees[i][j] == 0) {
        continue;
      }
      int next_dist = dist_x[i][j];
      int next_tree = j;
      while (next_dist > 0) {
        next_tree -= next_dist;
        next_dist = dist_x[i][next_tree];
        int tree_dist = j - next_tree;
        if (tree_dist + i >= N) {
          break;
        }
        if (trees[i + tree_dist][j] && trees[i + tree_dist][next_tree]) {
          count++;
        }
      }
    }
  }

  int rcount = 0;
  for (size_t i = 0; i < row; i++) {
    for (size_t j = row; j > 0; j--) {
      if (trees[i][j] == 0) {
        continue;
      }
      for (ssize_t k = j - 1; k >= 0;
           k--) { // can optimize, figure out when rotation would be to large
                  // and wouldnt fit in window
        // non-rotated tree?
        int tree_dist_x = j - k;
        if (trees[i][k]) {
          if (tree_dist_x + i >= N) {
            break;
          }
          if (trees[i + tree_dist_x][j] && trees[i + tree_dist_x][k]) {
            rcount++;
          }
        }
        // rotated tree?
        int next_dist_y = dist_y[i][k];
        int next_tree_x = k, next_tree_y = i;
        while (next_dist_y > 0) {
          next_tree_y -= next_dist_y;
          next_dist_y = dist_y[next_tree_y][next_tree_x];
          int tree_dist_y = i - next_tree_y;
          if (tree_dist_x + i >= N) {
            break;
          }
          if (k - tree_dist_y < 0) {
            break;
          }
          if (trees[i + tree_dist_x][j - tree_dist_y] &&
              trees[next_tree_y + tree_dist_x][k - tree_dist_y]) {
            rcount++;
          }
        }
      }
    }
  }

  clock_gettime(CLOCK_MONOTONIC, &t1);
  long ns =
      (long)(t1.tv_sec - t0.tv_sec) * 1000000000L + (t1.tv_nsec - t0.tv_nsec);
  fprintf(stderr, "%.3f\n", ns / 1000.0);

  printf("p1: %d\n", count);
  printf("p2: %d", rcount);
}
