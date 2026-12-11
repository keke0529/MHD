// ---------------------------------
//   Applied Current Density
//       by Takashi Kikuchi @ NUT
//            2012.5.11
// ---------------------------------
#include "MyDefine.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

extern	double	Time, J0, dz, dt, sigmat, V, Vt, sigmatotal, Io, P1, P11, P1e, P2, P2e;
extern	double	*Vi, *sigma, *I, *R, *Bext;
extern	double	*uold;


void VoltageDensity( void )
{	
	int i;
	double Vo, It, Ro;
	//double sigmat=0;
	Vo=10.;
	Io=1.;
	It=0.;
	Ro=1.;
	
	/*
	for( i=1; i<=Imax; i++ ){
		if( 900 <= i && i <= 999 ){
			sigmat += sigma[i];
		}
	}
	 */
	
	while ( 0.0001 < fabs(Io) ) {
		Vo=Vo-((1./Ro)*It);
		It=0.;
		V=0.;
		Ro=0.;
		P11=0;
		P1e=0;
		P2e=0;
		for( i=1; i<=Imax; i++ ){
			//Vi[i]=0.;
			R[i]=Channelheight/(sigma[i]*(Channelwidth*0.0001));
				if( 900 <= i && i <= 999 ){
					R[i]=Channelheight/(sigma[i]*(Channelwidth*0.0001));
					Vi[i]= uold[i]*Bext[i]*Channelheight;
					I[i]=(Vo-Vi[i])/R[i];
					It += I[i];
					V += Vi[i];
					Ro += 1./R[i];
					P11 +=sigma[i]*uold[i]*uold[i]*Bext[i]*Bext[i]/100;
				}
			
		}
		Io=fabs(It);
	}
	V=V/100.;
	Vt=Vo;
	sigmatotal=1./Ro;
	P2 +=(Vo*0.5)*(Vo*0.5)/sigmatotal*dt;
	P2e=(Vo*0.5)*(Vo*0.5)/sigmatotal;
	P1 +=P11*Channelwidth*0.01*Channelheight*0.25*dt;
	P1e=P11*Channelwidth*0.01*Channelheight*0.25;
}


