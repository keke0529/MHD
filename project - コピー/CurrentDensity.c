// ---------------------------------
//   Applied Current Density
//       by Takashi Kikuchi @ NUT
//            2012.5.11
// ---------------------------------
#include "MyDefine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

extern	double	Time, J0, dz, dt, sigmat, J, Je;
extern	double	*jy, *sigma, *jin, dttotal;
extern	double	*uold;

#define CurrentStart	251
#define CurrentEnd	750

void CurrentDensity( void )
{
	FILE *fpr;
	static double y[10000];
	static int data_count = 0;
	static int loaded = 0;
	
	int i,b;
	double c;
	double sigmat_local = 0.0;

	Je=0.0;

	if (!loaded) {
        fpr = fopen("current.csv", "r");

        if (fpr == NULL) {
            fprintf(stderr, "current.csv を開けません。\n");
            exit(EXIT_FAILURE);
        }

        while (data_count < 10000 &&
               fscanf(fpr, "%lf", &y[data_count]) == 1) {
            data_count++;
        }

        fclose(fpr);

        if (data_count == 0) {
            fprintf(stderr, "current.csv に数値がありません。\n");
            exit(EXIT_FAILURE);
        }

        loaded = 1;
        printf("current.csv: %d 個の数値を読み込みました。\n",
               data_count);
    }

    /* Convert simulation time to data index */
    c = Time * 1.e6;
    b = (int)c;

    if (b < 0) {
    fprintf(stderr, "電流データの番号が不正です。\n");
    exit(EXIT_FAILURE);
    }

    double current_value = 0.0;

    if (b < data_count) {
    current_value = y[b];
    }

    if (!USE_DISCHARGE) {
    current_value = 0.0;   /* 放電加熱を使わない設定（MyDefine.h の USE_DISCHARGE） */
    }

    double area = Channelwidth * (double)(CurrentEnd - CurrentStart + 1) * dz;

    for (i = 1; i <= Imax; i++) {
        jy[i] = 0.0;
        jin[i] = 0.0;

        if (251 <= i && i <= 750) {
            jy[i] = current_value / area;

            jin[i] = jy[i] * jy[i]
                   * (Channelheight * 0.01 * Channelwidth)
                   / sigma[i];

            J += jin[i] * dt;
            Je += jin[i];
        }
    }

    dttotal += dt;
}
