#define IM1 2147483563
#define IM2 2147483399
#define AM (1.0/IM1)
#define IMM1 (IM1-1)
#define IA1 40014
#define IA2 40692
#define IQ1 53668
#define IQ2 52774
#define IR1 12211
#define IR2 3791
#define NTAB 32
#define NDIV (1+IMM1/NTAB)
#define EPS 1.2e-7
#define RNMX (1.0-EPS)

#include <stdio.h>

double ran2(long *idum) {
  int j;
  long k;
  static long idum2 = 123456789;
  static long iy = 0;
  static long iv[NTAB];
  double temp;
  if (*idum <= 0) {
    if (-(*idum) < 1) *idum = 1; else *idum = -(*idum);
    idum2 = (*idum);
    for (j = NTAB + 7; j >= 0; j--) {
      k = (*idum) / IQ1;
      *idum = IA1 * (*idum - k * IQ1) - k * IR1;
      if (*idum < 0) *idum += IM1;
      if (j < NTAB) iv[j] = *idum;
    }
    iy = iv[0];
  }
  k = (*idum) / IQ1;
  *idum = IA1 * (*idum - k * IQ1) - k * IR1;
  if (*idum < 0) *idum += IM1;
  k = idum2 / IQ2;
  idum2 = IA2 * (idum2 - k * IQ2) - k * IR2;
  if (idum2 < 0) idum2 += IM2;
  j = iy / NDIV;
  iy = iv[j] - idum2;
  iv[j] = *idum;
  if (iy < 1) iy += IMM1;
  if ((temp = AM * iy) > RNMX) return RNMX; else return temp;
}

void picpost(FILE *picg, long L) {
  int margin = 4, scale = 4, translate = 80;
  float linewidth = 0.02;
  int bx_btm = translate - margin;
  int bx_top = translate + scale * L;

  fprintf(picg, "%%!PS-Adobe-2.0 \n");
  fprintf(picg, "%%%%BoundingBox: %d %d %d %d\n", bx_btm, bx_btm, bx_top, bx_top);



  fprintf(picg, "/pRed{newpath 0.2 0 360 arc 1 0 0 setrgbcolor fill}def\n");
  fprintf(picg, "/pWhite{newpath 0.2 0 360 arc 1 1 1 setrgbcolor fill}def\n");
  fprintf(picg, "/pBlue{newpath 0.2 0 360 arc 0 0 1 setrgbcolor fill}def\n");
  fprintf(picg, "/lBlack{0 0 0 setrgbcolor stroke}def\n");
  fprintf(picg, "/l{newpath moveto lineto lBlack}def\n");
  fprintf(picg, "%d %d translate\n%d %d scale %f setlinewidth\n", translate, translate, scale, scale, linewidth);
  fprintf(picg, "0.05 setlinewidth\n");
}

void mkEps(long lx, double T, long *status) {
  FILE *picg;
  char FILENAME1[60];
  sprintf(FILENAME1, "invperc_L_%ld_step_%03.0lf.eps", lx, T);
  picg = fopen(FILENAME1, "w");
  picpost(picg, lx);

  // Draw circular dots for each cell
  for (long i = 0; i < lx * lx; i++) {
    long x = i % lx, y = i / lx;

    if (status[i] == 0)
      fprintf(picg, "%lf %lf pWhite\n", x + 0.5, y + 0.5);
    else if (status[i] == 1)
      fprintf(picg, "%lf %lf pRed\n", x + 0.5, y + 0.5);
    else if (status[i] == 2)
      fprintf(picg, "%lf %lf pBlue\n", x + 0.5, y + 0.5);
  }

  // Now draw boundaries
  for (long i = 0; i < lx * lx; i++) {
    long x = i % lx, y = i / lx;

    // Right boundary
    if (x < lx - 1) {
      long nb = i + 1;
      if (status[i] != status[nb]) {
        if ((status[i] == 1 && status[nb] == 2) || (status[i] == 2 && status[nb] == 1)) {
          // Red-Blue boundary → sky blue
          fprintf(picg, "%ld %ld %ld %ld newpath moveto lineto 0.5 0.8 1 setrgbcolor stroke\n",
                  x + 1, y, x + 1, y + 1);
        } else {
          // Other boundary → black
          fprintf(picg, "%ld %ld %ld %ld l\n", x + 1, y, x + 1, y + 1);
        }
      }
    }

    // Top boundary
    if (y < lx - 1) {
      long nb = i + lx;
      if (status[i] != status[nb]) {
        if ((status[i] == 1 && status[nb] == 2) || (status[i] == 2 && status[nb] == 1)) {
          // Red-Blue boundary → sky blue
          fprintf(picg, "%ld %ld %ld %ld newpath moveto lineto 0.5 0.8 1 setrgbcolor stroke\n",
                  x, y + 1, x + 1, y + 1);
        } else {
          // Other boundary → black
          fprintf(picg, "%ld %ld %ld %ld l\n", x, y + 1, x + 1, y + 1);
        }
      }
    }
  }

  fprintf(picg, "showpage\n");
  fclose(picg);
}
