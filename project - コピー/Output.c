// -------------------------------------------
//   Output Function of Calculation Results
//       by Takashi Kikuchi @ NUT
//            2012.5.11
//       modified 2012.5.14 (add Bind)
// -------------------------------------------
#include "MyDefine.h"
#include "string.h"

extern	double	*jy, *rhoold, *uold, *Pressure, *rhonew, *I;
extern	double	*Bext, *Bind, *sigma;
extern	double	dz, Cs, Gamma;
extern	double	Time, Vt, V, sigmatotal, Io, P1, P1e, P2, P2e, dttotal, J, Je;
extern  double  *Pl, *Vis, *Temp;



void Output( void )
{
	int	i;
	double	rhoc, Jy, Pc, Sigma, Bx, pl, temp, CS;
	char	OutputFileName[102];
	FILE	*fpw;

	sprintf( OutputFileName, "Results_1.dat" );

	if( 0.0 == Time ){
		fpw= fopen( OutputFileName, "w" );
		fprintf( fpw, "# Time [s]\tz [m]\tuz [m/s]\tV [V]\tJ [J]\tPe [W]\tSigma [S/m]\tTemp [K]\tP [Pa]\tRho [kg/m^3]\tV [V]\tBx [T]\tCs [m/s]\tSigmatotal [ohm]\tIo [A]\t V(exit) [V]\tV(average) [V]\tV(kaihou) [V]\tV(0.00001ohm) [V]\tV(0.0001ohm) [V]\tV(0.001ohm) [V]\tV(0.01ohm) [V]\tV(0.1ohm) [V]\tV(1ohm) [V]\tV(10ohm) [V]\tV(100ohm) [V]\tV(1000ohm) [V]\tV(10000ohm) [V]\tV(100000ohm) [V]\tP1 [J]\tP2 [J]\tP1e [W]\tP2e [W]\tdttotal [s]\tinput [J]\tinput [W]\tImhd [A]\n" );
		
	}
	else{
		fpw= fopen( OutputFileName, "a" );
	}

	for( i=1; i<=Imax-1; i++ ){

		rhoc= 0.5*(rhoold[i-1]+rhoold[i]);
		Jy= jy[i];
		CS=Cs;
		//Jy= 0.5*(jy[i-1]+jy[i]);
		Pc= 0.5*(Pressure[i-1]+Pressure[i]);
		Sigma= 0.5*(sigma[i-1]+sigma[i]);
		Bx= Bext[i] + Bind[i];
		pl=0.5*(Pl[i-1]+Pl[i]);
		temp=0.5*(Temp[i-1]+Temp[i]);

/*�`���l���o���̕]�����s���ꍇ�͂��������R�����g�A�E�g����*/
/*		if( i == Imax-1 ){
			fprintf( fpw, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n", Time, dz*(double)(i-1), uold[i], Jy*Bx, Jy, Sigma, temp,Pc );
//			fprintf( fpw, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n", Time, dz*(double)(i-1), uold[i], Jy, rhoc, Pc, Bind[i], Sigma );
		}
	}
//	fprintf( fpw, "\n" );
*/
/*********************************************************/


/*�`���l�������S�̂̕]�����s���ꍇ�͂��������R�����g�A�E�g����*/
/*��//		 if( i == Imax-1 ){
			fprintf( fpw, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n", Time, dz*(double)(i-1), uold[i], Jy*Bx, Jy, Sigma, temp,Pc );
//			fprintf( fpw, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n", Time, dz*(double)(i-1), uold[i], Jy, rhoc, Pc, Bind[i], Sigma );
//		}
	}
	fprintf( fpw, "\n" );
��*/
/***********************************************************/

/*���͂̕]�����s���ꍇ�R�����g�A�E�g����*/
		 if( i == Imax-2 ){
			 fprintf( fpw, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n", Time, dz*(double)(i-1), uold[i], uold[i]*Bx*Channelheight, J, Jy, Sigma, temp, Pc, rhoc, V, Bx, sqrt( Gamma*Pressure[i]/rhonew[i]), sigmatotal, Io, uold[i]*Bx*Channelheight, V, Vt, Vt*(0.00001/(sigmatotal+0.00001)), Vt*(0.0001/(sigmatotal+0.0001)), Vt*(0.001/(sigmatotal+0.001)), Vt*(0.01/(sigmatotal+0.01)), Vt*(0.1/(sigmatotal+0.1)), Vt*(1./(sigmatotal+1.)), Vt*(10./(sigmatotal+10.)), Vt*(100./(sigmatotal+100.)), Vt*(1000./(sigmatotal+1000.)), Vt*(10000./(sigmatotal+10000.)), Vt*(100000./(sigmatotal+100000.)), P1, P2, P1e, P2e, dttotal, J, Je, Vt/sigmatotal);
//			fprintf( fpw, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n", Time, dz*(double)(i-1), uold[i], Jy, rhoc, Pc, Bind[i], Sigma );
		}
	}
//	fprintf( fpw, "\n" );

/*******************************************************/
	fclose( fpw );
}
