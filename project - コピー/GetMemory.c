// ---------------------------------
//   Memory Allocation for Arrays
//       by Takashi Kikuchi @ NUT
//            2012.5.11
//      modified 2012.5.14 (add Bind)
// ---------------------------------
#include "MyDefine.h"

extern	double	*Eold, *Enew, *Estar;
extern	double	*rhoold, *rhonew, *rhostar;
extern	double	*uold, *unew, *ustar;
extern	double	*Pressure;
extern	double	*Cv;
extern	double	*jy, *jin, *Bext, *Bind, *sigma,*Temp;
extern	double	*Temp,*Vis,*Bf;
extern  double  *Pl;
extern  double  *Vi;   // V は Variable.h で普通の数値 (double) なので、ここでは確保しない
extern  double  *R,*I;
extern	double	*ne, *jz, *Ey, *Ez, *beta;


void GetMemory( void )
{
	// calloc: 確保と同時に 0 で初期化する（Pl などを初期化せずに使っていたため）
	Eold= (double*)calloc( Imax+1, sizeof(double) );
	Estar= (double*)calloc( Imax+1, sizeof(double) );
	Enew= (double*)calloc( Imax+1, sizeof(double) );

	rhoold= (double*)calloc( Imax+1, sizeof(double) );
	rhostar= (double*)calloc( Imax+1, sizeof(double) );
	rhonew= (double*)calloc( Imax+1, sizeof(double) );

	uold= (double*)calloc( Imax+1, sizeof(double) );
	ustar= (double*)calloc( Imax+1, sizeof(double) );
	unew= (double*)calloc( Imax+1, sizeof(double) );

	Pressure= (double*)calloc( Imax+1, sizeof(double) );

	Cv= (double*)calloc( Imax+1, sizeof(double) );
	
	jy= (double*)calloc( Imax+1, sizeof(double) );
	jin= (double*)calloc( Imax+1, sizeof(double) );
	Bext= (double*)calloc( Imax+1, sizeof(double) );
	Bind= (double*)calloc( Imax+1, sizeof(double) );
	sigma= (double*)calloc( Imax+1, sizeof(double) );

	Temp= (double*)calloc( Imax+1, sizeof(double) );
	Vis= (double*)calloc( Imax+1, sizeof(double) );
	Bf= (double*)calloc( Imax+1, sizeof(double) );
	Pl= (double*)calloc( Imax+1, sizeof(double) );
	
	Vi= (double*)calloc( Imax+1, sizeof(double) );
	
	R= (double*)calloc( Imax+1, sizeof(double) );
	I= (double*)calloc( Imax+1, sizeof(double) );

	ne= (double*)calloc( Imax+1, sizeof(double) );
	jz= (double*)calloc( Imax+1, sizeof(double) );
	Ey= (double*)calloc( Imax+1, sizeof(double) );
	Ez= (double*)calloc( Imax+1, sizeof(double) );
	beta= (double*)calloc( Imax+1, sizeof(double) );
}
