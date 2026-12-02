
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 32
#define MAX_NODES 1028
#define NUM_CONNECTIONS 1000

#define DISTANCE(a, b)                                                         \
  sqrt(pow((double)a.x - (double)b.x, 2) + pow((double)a.y - (double)b.y, 2) + \
       pow((double)a.z - (double)b.z, 2))

#define MIN(a, b) a < b ? a : b;
#define MAX(a, b) a > b ? a : b;

typedef struct Node {
  int32_t x;
  int32_t y;
  int32_t z;
  size_t circuit_id;
  size_t id;
} node;

typedef struct Edge {
  node *a;
  node *b;
  double distance;
} edge;

int compare_edges(const void *a, const void *b) {
  double d_a = ((const edge *)a)->distance;
  double d_b = ((const edge *)b)->distance;
  if (d_a == d_b)
    return 0;
  return d_a < d_b ? -1 : 1;
}

int compare_sizes_inc(const void *a, const void *b) {
  size_t v_a = *((size_t *)a);
  size_t v_b = *((size_t *)b);
  if (v_a == v_b)
    return 0;
  return v_a < v_b ? 1 : -1;
}

int get_circuit(node nodes[], size_t idx) {
  if (nodes[idx].circuit_id == idx) {
    return idx;
  }
  return get_circuit(nodes, nodes[idx].circuit_id);
}

int main() {
  FILE *fp;

  fp = fopen("/dev/stdin", "r");
  if (fp == NULL) {
    exit(EXIT_FAILURE);
  }

  node nodes[MAX_NODES];

  char buf[MAX_LINE_LEN];
  char *token;
  size_t num_nodes = 0;

  while (fgets(buf, MAX_LINE_LEN, fp)) {
    int32_t *coord = &nodes[num_nodes].x;
    token = strtok(buf, ",");
    while (token != NULL) {
      *coord = (int32_t)strtoul(token, NULL, 10);
      coord++;
      token = strtok(NULL, ",");
    }
    nodes[num_nodes].circuit_id = nodes[num_nodes].id = num_nodes;
    num_nodes++;
  }

  const size_t n_edges = (num_nodes * (num_nodes - 1)) / 2;
  edge *edges = malloc(n_edges * sizeof(edge));
  size_t idx = 0;
  for (size_t i = 0; i < num_nodes; i++) {
    for (size_t j = i + 1; j < num_nodes; j++) {
      double d = DISTANCE(nodes[i], nodes[j]);
      edges[idx++] = (edge){
          .a = &nodes[i],
          .b = &nodes[j],
          .distance = d,
      };
    }
  }

  qsort(edges, n_edges, sizeof(edge), compare_edges);
  size_t circuit_sizes[num_nodes];

  for (size_t i = 0; i < num_nodes; i++) {
    circuit_sizes[i] = 1;
  }

  int64_t part2 = -1;
  size_t i;
  for (i = 0; i < NUM_CONNECTIONS; i++) {
    edge e = edges[i]; // i-th shortest connection
    size_t cid_a = get_circuit(nodes, e.a->id);
    size_t cid_b = get_circuit(nodes, e.b->id);
    if (cid_a == cid_b) {
      continue;
    }
    size_t min_circuit_id = MIN(cid_a, cid_b);
    size_t max_circuit_id = MAX(cid_a, cid_b);
    nodes[cid_a].circuit_id = min_circuit_id;
    nodes[cid_b].circuit_id = min_circuit_id;
    circuit_sizes[min_circuit_id] += circuit_sizes[max_circuit_id];
    circuit_sizes[max_circuit_id] = 0;
    if (circuit_sizes[min_circuit_id] == num_nodes) {
      part2 = (int64_t)e.a->x * (int64_t)e.a->y;
    }
  }

  while (part2 == -1) {
    edge e = edges[i++]; // i-th shortest connection
    size_t cid_a = get_circuit(nodes, e.a->id);
    size_t cid_b = get_circuit(nodes, e.b->id);
    if (cid_a == cid_b) {
      continue;
    }
    size_t min_circuit_id = MIN(cid_a, cid_b);
    size_t max_circuit_id = MAX(cid_a, cid_b);
    nodes[cid_a].circuit_id = min_circuit_id;
    nodes[cid_b].circuit_id = min_circuit_id;
    circuit_sizes[min_circuit_id] += circuit_sizes[max_circuit_id];
    circuit_sizes[max_circuit_id] = 0;
    if (circuit_sizes[min_circuit_id] == num_nodes) {
      part2 = (int64_t)e.a->x * (int64_t)e.b->x;
      break;
    }
  }

  qsort(circuit_sizes, num_nodes, sizeof(size_t), compare_sizes_inc);

  printf("Part 1: %llu\n", (uint64_t)circuit_sizes[0] *
                               (uint64_t)circuit_sizes[1] *
                               (uint64_t)circuit_sizes[2]);

  printf("Part 2: %llu\n", part2);
}
