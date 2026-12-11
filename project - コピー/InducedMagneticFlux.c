// -------------------------------------------------------
//   Magnetic Flux Density induced by Discharge Current
//       by Takashi Kikuchi @ NUT
//            2012.5.16
// -------------------------------------------------------
#include "MyDefine.h"

extern	double	dz, Time;
extern	double	*jy, *Bind;


void InducedMagneticFlux( void )
{
	int	i;
	double	zz, Reff;


	for( i=0; i<=Imax; i++ ){
		Bind[i]= 0.0;
	}

	if( DischargeStart < Time && Time < DischargeEnd ){
		for( i=0; i<=Imax; i++ ){
			
			zz= (double)(i-1) * dz;
			
			Reff= zz - ChannelLength/2.;   // Effective Radius of Induced Magnetic Flux Density [m]
			
			if( ElectrodeStart <= zz && zz <= ElectrodeEnd ){   // Inside Electrode
				Bind[i]= MU0 * Reff * 15.e-3 * jy[i] / ( 2.*fabs(Reff) + 15.e-3 );
			}
			else{   // Outside Electrode
				Bind[i]= 0.5*MU0*I0 / ( 2.*fabs(Reff) + 20.e-3 ) * Reff/fabs(Reff);
			}
		}
	}
}
