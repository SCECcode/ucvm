// latlon2grid.c
//
// convert latlon to grid points(ucvm_point_t)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "um_dtypes.h"

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <input_lon_lat.txt> <output_grid.bin>\n", argv[0]);
    return 1;
  }

  const char *infile = argv[1];
  const char *outfile = argv[2];

  FILE *in = fopen(infile, "r");
  if (!in) {
    perror("Failed to open input text file");
    return 1;
  }

  FILE *out = fopen(outfile, "wb");
  if (!out) {
    perror("Failed to open output binary grid file");
    fclose(in);
    return 1;
  }

  char line[1024];
  size_t line_num = 0;
  size_t count = 0;

  while (fgets(line, sizeof(line), in)) {
    line_num++;

    /* Skip leading whitespace */
    char *p = line;
    while (isspace((unsigned char)*p)) p++;

    /* Skip blank lines and '#' comment lines */
    if (*p == '\0' || *p == '#') {
      continue;
    }

    double lon = 0.0, lat = 0.0, z = 0.0;
    /* Supports whitespace- or comma-separated lon, lat (and optional 3rd column) */
    int parsed = sscanf(p, "%lf , %lf , %lf", &lon, &lat, &z);
    if (parsed < 2) {
      parsed = sscanf(p, "%lf %lf %lf", &lon, &lat, &z);
    }

    if (parsed < 2) {
      fprintf(stderr, "Parse error on line %zu: %s", line_num, line);
      fclose(in);
      fclose(out);
      return 1;
    }

    ucvm_point_t pt;
    pt.coord[0] = lon;
    pt.coord[1] = lat;
    pt.coord[2] = (parsed == 3) ? z : 0.0;

    if (fwrite(&pt, sizeof(ucvm_point_t), 1, out) != 1) {
      perror("Failed to write ucvm_point_t record");
      fclose(in);
      fclose(out);
      return 1;
    }

    count++;
  }

  fclose(in);
  fclose(out);

  printf("Wrote %zu ucvm_point_t records (%zu bytes) to %s\n",
         count, count * sizeof(ucvm_point_t), outfile);
  return 0;
}

