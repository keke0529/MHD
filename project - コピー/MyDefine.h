// ----------------------------------------------------------------
//   Definitions of 1D MHD Acceleration in Linear Faraday Type
//                    by Takashi Kikuchi @ NUT
//                                2012.5.11
// ----------------------------------------------------------------
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define	Imax	1000   // Number of Grids in Space
#define	Nmax	360000000000   // Maximum Time Iteration Number

#define ECharge 1.6022e-19  /* --- Electron Charge [C] --- */
#define EMass   9.1095e-31    /* --- Electron Mass [kg] --- */
#define clight  2.9979e8        /* --- Speed of Light in Vacuum [m/sec] --- */
#define AMU     1.6605e-27     /* --- Atomic Mass Unit [kg] --- */
#define EPS0    8.854187817e-12   // Permittivity in Vacuum [F/m]
#define MU0     1.2566370614e-6   // Permeability in Vacuum [H/m]
#define Pi      3.14159   // Circumference Ratio
#define Energy1eV 1.60217733e-12    /* --- Energy [erg] of 1eV --- */
#define ProtonMass      1.6726e-27     /* --- Atomic Mass Unit [kg] --- */
#define kB      1.3807e-23      // Boltzmann Constant [J/K]

#define EndTime 10000.e-6	// Calculation End Time [sec]

#define	I0	(-1.2e3)	// Peak Current applied by Discharge [kA]
#define	DischargeStart	0.	// Beginning Time of Discharge [sec]
#define	DischargeEnd	500.e-6	// End Time of Discharge [sec]
#define	Inputenergy		27.		// Inputenergy [J]


#define	ChannelLength	100.e-3	// Channel Length [m]
#define	Channelheight	20.e-3	// Channel height [m]
#define	Channelwidth	20.e-3	// Channel width [m]
#define	ElectrodeLength	10.e-3	// Electrode Length [m]

#define	ElectrodeStart	90.e-3//(ChannelLength/2+ElectrodeLength)	// Left of Electrode [m]
#define	ElectrodeEnd	100.e-3//(ChannelLength-ElectrodeLength)	// Right of Electrode [m]

#define B0	0.7// Maximum Value of Applied Magnetic Flux Density [T]
