// -------------------------------------------
//   Shift Array Values from "new" to "old"
//       by Takashi Kikuchi @ NUT
//            2012.5.11
// -------------------------------------------
#include "MyDefine.h"

extern	double	*rhoold, *Eold, *uold;
extern	double	*rhonew, *Enew, *unew;


void Shift( void )
{
	int	i;

	for( i=0; i<=Imax; i++ ){
		rhoold[i]= rhonew[i];
		Eold[i]= Enew[i];
		uold[i]= unew[i];
	}
}
