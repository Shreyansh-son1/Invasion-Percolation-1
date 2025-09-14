//================== percolation.c ==================

//de1b9c091c1b57366622f7d47939d94f

#include <stdio.h>
#include "jnana.h"

#define L 64
#define LL (L * L)
#define MAX_STEPS 100000
#define SNAP_INTERVAL 50

int main() {
  long status[LL];       // 0: unoccupied, 1: occupied, 2: invaded
  long fnebor[LL][4];
  long i, j, step;
  long iseed = -99999;

  // Setup neighbor list without vertical wraparound
  for (i = 0; i < LL; ++i) {
    // Right neighbor (no wraparound)
    fnebor[i][0] = (i % L == L - 1) ? -1 : i + 1;

    // Up neighbor (no wraparound)
    fnebor[i][1] = (i / L == L - 1) ? -1 : i + L;

    // Left neighbor (no wraparound)
    fnebor[i][2] = (i % L == 0) ? -1 : i - 1;

    // Down neighbor (no wraparound)
    fnebor[i][3] = (i / L == 0) ? -1 : i - L;
  }

  // Initialize lattice with 60% occupied sites
  for (i = 0; i < LL; ++i) {
    double r = ran2(&iseed);
    status[i] = (r < 0.4) ? 1 : 0;
  }

  // Start invasion from all unoccupied sites in the bottom row (y = 0)
  for (i = 0; i < L; ++i) {
    long idx = i;
    if (status[idx] == 0) status[idx] = 2;
  }

  // Save initial state
  mkEps(L, 0, status);

  for (step = 1; step <= MAX_STEPS; ++step) {
    long best_site = -1;
    double best_val = 2.0;

    for (i = 0; i < LL; ++i) {
      if (status[i] == 2) {
        for (j = 0; j < 4; ++j) {
          long nb = fnebor[i][j];
          if (nb != -1 && status[nb] == 0) {
            double r = ran2(&iseed);
            if (r < best_val) {
              best_val = r;
              best_site = nb;
            }
          }
        }
      }
    }

    if (best_site >= 0) {
      status[best_site] = 2; // invade
    } else {
      break; // no more sites to invade
    }

    if (step % SNAP_INTERVAL == 0) {
      mkEps(L, step, status);
    }
  }

  // Final snapshot
  mkEps(L, step, status);
  return 0;
}
