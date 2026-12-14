// ------------------------------------
//   Time Step Width (dt) Controller
//       by Takashi Kikuchi @ NUT
//            2012.5.11
// ------------------------------------
#include "MyDefine.h"

extern	double	Gamma;
extern	double	dt, dz,Cs;
extern	double	*unew, *Pressure, *rhonew;
extern	double	dtMHD;   // ローレンツ力の項から決まる時間刻みの上限（Accelerator.c）


void dtControl( void )
{
	int	i;
	double	umax= 0.;

	for( i=2; i<=Imax-2; i++ ){
		Cs= sqrt( Gamma*Pressure[i]/rhonew[i] );   // Sound Speed [m/s]
		if( umax < fabs(unew[i])+Cs ) umax= fabs(unew[i])+Cs;
	}

	dt= 0.05 * dz / umax;
	if( dt > dtMHD ) dt= dtMHD;
}
