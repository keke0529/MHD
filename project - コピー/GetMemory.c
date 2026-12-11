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
extern  double  *V,*Vi;
extern  double  *R,*I;


void GetMemory( void )
{
	Eold= (double*)malloc( (Imax+1)*sizeof(double) );
	Estar= (double*)malloc( (Imax+1)*sizeof(double) );
	Enew= (double*)malloc( (Imax+1)*sizeof(double) );

	rhoold= (double*)malloc( (Imax+1)*sizeof(double) );
	rhostar= (double*)malloc( (Imax+1)*sizeof(double) );
	rhonew= (double*)malloc( (Imax+1)*sizeof(double) );

	uold= (double*)malloc( (Imax+1)*sizeof(double) );
	ustar= (double*)malloc( (Imax+1)*sizeof(double) );
	unew= (double*)malloc( (Imax+1)*sizeof(double) );

	Pressure= (double*)malloc( (Imax+1)*sizeof(double) );

	Cv= (double*)malloc( (Imax+1)*sizeof(double) );
	
	jy= (double*)malloc( (Imax+1)*sizeof(double) );
	jin= (double*)malloc( (Imax+1)*sizeof(double) );
	Bext= (double*)malloc( (Imax+1)*sizeof(double) );
	Bind= (double*)malloc( (Imax+1)*sizeof(double) );
	sigma= (double*)malloc( (Imax+1)*sizeof(double) );

	Temp= (double*)malloc( (Imax+1)*sizeof(double) );
	Vis= (double*)malloc( (Imax+1)*sizeof(double) );
	Bf= (double*)malloc( (Imax+1)*sizeof(double) );
	Pl= (double*)malloc( (Imax+1)*sizeof(double) );
	
	Vi= (double*)malloc( (Imax+1)*sizeof(double) );
	V= (double*)malloc( (Imax+1)*sizeof(double) );
	
	R= (double*)malloc( (Imax+1)*sizeof(double) );
	I= (double*)malloc( (Imax+1)*sizeof(double) );
}
