// -------------------------------------------
//   Output Function2 of Calculation Results
//       by Takashi Kikuchi @ NUT
//            2012.5.11
//       modified 2012.5.14 (add Bind)
// -------------------------------------------
#include "MyDefine.h"

extern	double	*jy, *jin, *rhoold, *uold, *Pressure, *rhonew;
extern	double	*Bext, *Bind, *sigma;
extern	double	dz, Cs, Gamma;
extern	double	Time, J;
extern  double  *Pl, *Vis, *Temp;
extern  double  V, *Vi;



void Output2( void )
{
	int	i;
	double	rhoc, Jy, Pc, Sigma, Bx,pl,temp, JJ, CS, VP, VV, Jin;
	char	OutputFileName2[102];
	FILE	*fpw;

	sprintf( OutputFileName2, "Results2_2.dat" );

	if( 0.0 == Time ){
		fpw= fopen( OutputFileName2, "w" );
		fprintf( fpw, "# Time [s]\tz [m]\tuz [m/s]\tV [V]\tJ [W]\tE [J]\tPe [J]\tP [W]\tSigma [S/m]\tTemp [K]\tP [Pa]\tRho [kg/m^3]\tBx [T]\tCs [m/s]\tinput [W]\n" );
	}
	else{
		fpw= fopen( OutputFileName2, "a" );
	}

	for( i=1; i<=Imax-1; i++ ){

		rhoc= 0.5*(rhoold[i-1]+rhoold[i]);
		Jy= jy[i];
		Jin=jin[i];
		VP=0.5*(Vi[i-1]+Vi[i]);
		JJ=J;
		VV=V;
		CS=Cs;
		//Jy= 0.5*(jy[i-1]+jy[i]);
		Pc= 0.5*(Pressure[i-1]+Pressure[i]);
		Sigma= 0.5*(sigma[i-1]+sigma[i]);
		Bx= Bext[i] + Bind[i];
		pl=0.5*(Pl[i-1]+Pl[i]);
		temp=0.5*(Temp[i-1]+Temp[i]);

/*チャネル出口の評価を行う場合はこっちをコメントアウト解除*/
/*←		if( i == Imax-1 ){
			fprintf( fpw, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n", Time, dz*(double)(i-1), uold[i], Jy*Bx, Jy, Sigma, temp,Pc );
//			fprintf( fpw, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n", Time, dz*(double)(i-1), uold[i], Jy, rhoc, Pc, Bind[i], Sigma );
		}
	}
//	fprintf( fpw, "\n" );
→*/
/*********************************************************/


/*チャネル内部全体の評価を行う場合はこっちをコメントアウト解除*/
//		 if( i == Imax-1 ){
			fprintf( fpw, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n", Time, dz*(double)(i-1), uold[i], uold[i]*Bx*Channelheight, Jy, JJ, VV, VP, Sigma, temp, Pc, rhoc, Bx, Cs= sqrt( Gamma*Pressure[i]/rhonew[i] ), Jin);
//			fprintf( fpw, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n", Time, dz*(double)(i-1), uold[i], Jy, rhoc, Pc, Bind[i], Sigma );
//		}
	}
	fprintf( fpw, "\n" );

/***********************************************************/

/*推力の評価を行う場合コメントアウト解除*/
/*←		 if( i == Imax-1 ){
			fprintf( fpw, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n", Time, dz*(double)(i-1), uold[i], rhoc, rhoc,rhoc*uold[i]*0.0004 ,rhoc*uold[i]*uold[i]*0.0004,rhoc*uold[i]*uold[i]*0.0004, 100*(uold[i]*((rhoc*uold[i]*uold[i]*0.0004))/280000));//推力，推進効率[%]を計算し出力
//			fprintf( fpw, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n", Time, dz*(double)(i-1), uold[i], Jy, rhoc, Pc, Bind[i], Sigma );
		}
	}
//	fprintf( fpw, "\n" );
→*/
/*******************************************************/
	fclose( fpw );
}
