#include "MyDefine.h"

extern	double	*Eold, *Enew, *Estar;
extern	double	*rhoold, *rhonew, *rhostar;
extern	double	*uold, *unew, *ustar;
extern	double	*Pressure, *Cv, *jy, *jin, *Bext, *Bind, *sigma;
extern	double	*Temp, *Vis, *Bf, *Pl, *Vi, *R, *I;
extern	double	*ne, *jz, *Ey, *Ez, *beta;

// GetMemory で確保した配列を解放する
void FreeMemory( void )
{
	free( Eold );  free( Estar );  free( Enew );
	free( rhoold );  free( rhostar );  free( rhonew );
	free( uold );  free( ustar );  free( unew );
	free( Pressure );  free( Cv );
	free( jy );  free( jin );  free( Bext );  free( Bind );  free( sigma );
	free( Temp );  free( Vis );  free( Bf );  free( Pl );
	free( Vi );  free( R );  free( I );
	free( ne );  free( jz );  free( Ey );  free( Ez );  free( beta );
}
