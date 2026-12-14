// ---------------------------------
//   Energy Equation Solver
//       by Takashi Kikuchi @ NUT
//            2012.5.11
//			modified 2013.8.29 (2nd-Order Upwind)
//			modified 2013.8.30 (3rd-Order Upwind & MmB)
// ---------------------------------
#include "MyDefine.h"

extern	double	*Enew, *Estar, *Eold;
extern	double	*uold, *Pressure;
extern	double	*jy, *jz, *sigma;
extern	double	*Bext, *Bind;

// ローレンツ力がガスにする仕事 u・(j×B) [W/m^3]（セル中心の値）
//   運動方程式 NSEq.c の力 -jy*Bx と同じ向きの約束で計算する
static double LorentzWork( int i )
{
	double uc= 0.5*( uold[i] + uold[i+1] );
	double Bc= Bext[i] + Bind[i];   // Accelerator.c と同じくセルの値
	return -jy[i]*Bc*uc;
}
extern	double	dt, dz;


void EnergyEq( void )
{
	int	i, iup;
	double	U;
	double	ffmin, ffmax;

	
	i=1;
	U= 0.5*( uold[i] + uold[i+1] );
	
	// --- Advection Term ---
	if( U < 0. ){
		Estar[i]= Eold[i] - dt/dz*U*( (Eold[i+1]+Pressure[i+1]) - (Eold[i]+Pressure[i]) );
	}
	else{
		Estar[i]= Eold[i] - dt/dz*U*( (Eold[i]+Pressure[i]) - (Eold[i-1]+Pressure[i-1]) );
	}
	
	// --- Non-Advection Term ---
	Enew[i]= Estar[i] + dt*(jy[i]*jy[i]+jz[i]*jz[i])/sigma[i] + dt*LorentzWork( i ) - dt/dz*(Eold[i]+Pressure[i])*(uold[i+1]-uold[i]);
	

	for( i=2; i<=Imax-3; i++ ){

		U= 0.5*( uold[i] + uold[i+1] );

		// --- Advection Term ---
		if( U < 0. ){
//			Estar[i]= Eold[i] - dt/dz*U*( (Eold[i+1]+Pressure[i+1]) - (Eold[i]+Pressure[i]) );	// 1st-Order Upwind
//			Estar[i]= Eold[i] - U*dt*( -(Eold[i+2]+Pressure[i+2]) + 4.*(Eold[i+1]+Pressure[i+1]) - 3.*(Eold[i]+Pressure[i]) ) / (2.*dz);	// 2nd-Order Upwind
			Estar[i]= Eold[i] - U*dt*( -(Eold[i+2]+Pressure[i+2]) + 6.*(Eold[i+1]+Pressure[i+1]) - 3.*(Eold[i]+Pressure[i]) - 2.*(Eold[i-1]+Pressure[i-1]) ) / (6.*dz);	// 3rd-Order Upwind
		}
		else{
//			Estar[i]= Eold[i] - dt/dz*U*( (Eold[i]+Pressure[i]) - (Eold[i-1]+Pressure[i-1]) );	// 1st-Order Upwind
//			Estar[i]= Eold[i] - U*dt*( 3.*(Eold[i]+Pressure[i]) - 4.*(Eold[i-1]+Pressure[i-1]) + (Eold[i-2]+Pressure[i-2]) ) / (2.*dz);	// 2nd-Order Upwind
			Estar[i]= Eold[i] - U*dt*( 2.*(Eold[i+1]+Pressure[i+1]) + 3.*(Eold[i]+Pressure[i]) - 6.*(Eold[i-1]+Pressure[i-1]) + (Eold[i-2]+Pressure[i-2]) ) / (6.*dz);	// 3rd-Order Upwind
		}


		// --- MmB (Maximum and Minimum Bound) Scheme ---
		iup= i-1;
		if( U < 0. ){
			iup= i+1;
		}
		
		ffmax= Eold[i];
		if( ffmax < Eold[iup] ) ffmax= Eold[iup];
		if( Estar[i] > ffmax ) Estar[i]= ffmax;
		
		ffmin= Eold[i];
		if( ffmin > Eold[iup] ) ffmin= Eold[iup];
		if( Estar[i] < ffmin ) Estar[i]= ffmin;
		
		
		// --- Non-Advection Term ---
		Enew[i]= Estar[i] + dt*(jy[i]*jy[i]+jz[i]*jz[i])/sigma[i] + dt*LorentzWork( i ) - dt/dz*(Eold[i]+Pressure[i])*(uold[i+1]-uold[i]);
	}
	
	
	i=Imax-2;
	U= 0.5*( uold[i] + uold[i+1] );
	
	// --- Advection Term ---
	if( U < 0. ){
		Estar[i]= Eold[i] - dt/dz*U*( (Eold[i+1]+Pressure[i+1]) - (Eold[i]+Pressure[i]) );
	}
	else{
		Estar[i]= Eold[i] - dt/dz*U*( (Eold[i]+Pressure[i]) - (Eold[i-1]+Pressure[i-1]) );
	}

	// --- Non-Advection Term ---
	Enew[i]= Estar[i] + dt*(jy[i]*jy[i]+jz[i]*jz[i])/sigma[i] + dt*LorentzWork( i ) - dt/dz*(Eold[i]+Pressure[i])*(uold[i+1]-uold[i]);

}