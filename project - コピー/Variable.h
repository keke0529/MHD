// ----------------------------------------------------------------
//   Variables of 1D MHD Acceleration in Linear Faraday Type
//                    by Takashi Kikuchi @ NUT
//                                2012.5.11
//                                modified 2012.5.14 (add Bind)
// ----------------------------------------------------------------
double	*Eold, *Enew, *Estar, *Ebar;   // Total Energy of Unit Volume [J/m^3]
double	*rhoold, *rhonew, *rhostar, *rhobar;   // Mass Density [kg/m^3]
double	*uold, *unew, *ustar, *ubar;   // Velocity [m/s]
double	*Pressure;   // Pressure [Pa]
double	*jy;   // Current Density [A/m^2]
double	*jin;   // input power [W]
double	V,Vt;
double	*Vi;
double	*I;
double	*R;

double  *Temp;   //curend
double  *Vis;
double  *Bf;
double  *Pl;
double  J, Je;
double	P1, P11, P1e, P2, P2e;
double	Cs;
double	dttotal;

double	*Bext;   // Magnetic Flux Density applied by External Magnet [T]
double	*Bind;   // Magnetic Flux Density induced by Discharge Current [T]
double	*sigma;   // Electrical Conductivity [S/m]
double	*ne;   // Electron Density [m^-3]（ステップ3で追加）
double	*jz;   // 流れ方向の電流密度 [A/m^2]（ホール電流）
double	*Ey, *Ez;   // 電場 [V/m]
double	*beta;   // ホールパラメータ
double	*Cv;   // Specific Heat [J/kg-K]
double	dz;   // Spatial Grid Size [m]
double	dt;   // Time Step Width [sec]
double	Time;   // Time [sec]
double	u0, Tg0, rho0, J0;   // Initail and Normalized Values
double	Gamma;   // Specific Heat Ratio
double	OutputStep;   // Output Time Step [sec] of Calculation Results
double  sigmatotal;
double  Io;