// ----------------------------------------------------------------
//   MHD 加速機（ステップ3で追加）
//
//   座標: 流れ z、電極間（高さ）y、磁場 x
//   ホール効果を含むオームの法則（一般化オームの法則、イオンスリップは無視）:
//       j + (β/B) j×B = σ (E + u×B)
//   1次元なので j = (0, jy, jz), B = (B, 0, 0), u = (0, 0, u) として、
//       y 成分:  jy + β jz = σ (Ey + uB)
//       z 成分:  jz - β jy = σ Ez
//   β = σB/(ne e) はホールパラメータ（電子が衝突までに回る回数の目安）
//   流れの向きの力は (j×B)_z = -jy B（NSEq.c の -Jy*Bx と同じ）
//
//   電極のつなぎ方（ACC_MODE）
//     F: ファラデー型。電極を対ごとに別の電源につなぎ、各対に電圧 V をかける。
//        細かく分割した電極で軸方向の電流は流れない (jz = 0)。
//        Ey = -V/h,  jy = σ(Ey + uB)
//     H: ホール型。上下の電極を短絡し (Ey = 0)、流路の両端の間に電圧 VH をかける。
//        jz は流路のどこでも同じ（1次元の電流連続）。∫Ez dz = VH となるように jz を決める。
//     D: ダイアゴナル型。上の電極と、角度 θ だけ下流にずれた下の電極を短絡し、
//        両端の間に電圧 VH をかける。短絡した2点は同じ電位なので
//        Ey h + Ez (h tanθ) = 0  →  Ey = -tanθ Ez
//        θ = 0 でホール型と同じになる。
//
//   ※ ホール型・ダイアゴナル型で「電流」を一定にすると、このスズの条件では計算が
//      発散する（加速 → 密度が下がる → 電子密度が下がる → さらに加速、の悪循環）。
//      電圧を一定にすると、イオンが軸方向の電場 Ez で押される形になり安定する。
//
//   条件はファイル acc_params.txt から読む（なければ下の初期値を使う）
// ----------------------------------------------------------------
#include "MyDefine.h"
#include <string.h>

extern	double	*uold, *rhoold, *rhonew, *Pressure, *Temp;
extern	double	*jy, *jz, *Ey, *Ez, *beta, *sigma, *ne, *Bext, *Bind;
extern	double	dz, dt, Time;

// --- 加速機の条件（初期値） ---
char	AccMode= 'F';	// F: ファラデー型, H: ホール型, D: ダイアゴナル型, N: 電流を流さない
double	AccV= 40.;	// ファラデー型の電極1対あたりの電圧 [V]
double	AccVH= 2.;	// ホール型・ダイアゴナル型の両端の電圧 [V]（正で下流向きに加速）
double	AccTheta= 0.;	// ダイアゴナル型の接続角度 [度]（0 でホール型と同じ）
double	AccB= 1.0;	// 磁束密度 [T]
double	AccStart= 40.e-3;	// 加速区間の始まり [m]
double	AccEnd= 60.e-3;	// 加速区間の終わり [m]
double	AccRamp= 0.;	// 電圧を少しずつ上げる時間 [s]（0 ならいきなりかける）
				//   ファラデー型: 開放電圧 u_in*B*h から V まで、ホール型・ダイアゴナル型: 0 から VH まで
double	SnapStep= 10.e-6;	// 速度分布のスナップショットを出す間隔 [s]

double	dtMHD= 1.;	// ローレンツ力の項が安定に解ける時間刻み [s]（dtControl.c で使う）

// 集計値（OutputAcc で出力）
static double	Pin, Fz, Wlor, Qjoule, IF, VH;


static int InAcc( int i )
{
	double zz= (double)(i-1) * dz;
	return ( AccStart <= zz && zz <= AccEnd );
}


void ReadAccParams( void )
{
	FILE *fp;
	char key[64], val[64];

	fp= fopen( "acc_params.txt", "r" );
	if( fp != NULL ){
		while( fscanf( fp, "%63s %63s", key, val ) == 2 ){
			if( key[0] == '#' ){ int c; while( (c=fgetc(fp)) != '\n' && c != EOF ); continue; }
			if( !strcmp( key, "mode" ) ) AccMode= val[0];
			else if( !strcmp( key, "V" ) ) AccV= atof( val );
			else if( !strcmp( key, "VH" ) ) AccVH= atof( val );
			else if( !strcmp( key, "theta" ) ) AccTheta= atof( val );
			else if( !strcmp( key, "B" ) ) AccB= atof( val );
			else if( !strcmp( key, "start" ) ) AccStart= atof( val );
			else if( !strcmp( key, "end" ) ) AccEnd= atof( val );
			else if( !strcmp( key, "ramp" ) ) AccRamp= atof( val );
			else if( !strcmp( key, "snap" ) ) SnapStep= atof( val );
			else fprintf( stderr, "acc_params.txt: 知らない項目 %s\n", key );
		}
		fclose( fp );
	}
	printf( "加速機: 型=%c  V=%g V  VH=%g V  θ=%g 度  B=%g T  区間 %g〜%g mm  ramp=%g s  格子数=%d\n",
		AccMode, AccV, AccVH, AccTheta, AccB, AccStart*1e3, AccEnd*1e3, AccRamp, Imax );
}


// 外部磁場を設定する（InitialCondition から呼ぶ）
void SetAccMagnet( void )
{
	int i;
	for( i=0; i<=Imax; i++ ){
		Bext[i]= InAcc( i ) ? AccB : 0.;
	}
}


// 加速区間の電流密度 jy, jz と電場 Ey, Ez を求める（CurrentDensity の後に呼ぶ）
void AcceleratorCurrent( void )
{
	int i;
	double uc, B, s, b, a, D, jzz, Eyy, Ezz, jyy, A, p, coef;

	static int warned= 0;
	double Sa, Sb, jzall= 0.;
	double f, Vnow, VHnow;

	// 電圧を少しずつ上げる（ramp）
	f= ( AccRamp > 0. && Time < AccRamp ) ? Time/AccRamp : 1.;
	Vnow= Uin0*AccB*Channelheight + f*( AccV - Uin0*AccB*Channelheight );
	if( AccRamp <= 0. ) Vnow= AccV;
	VHnow= f*AccVH;

	a= tan( AccTheta * Pi / 180. );
	if( AccMode == 'H' ) a= 0.;
	A= Channelheight * Channelwidth;   // 流路の断面積 [m^2]
	Pin= Fz= Wlor= Qjoule= IF= VH= 0.;
	dtMHD= 1.;

	// ホール型・ダイアゴナル型: 各セルで Ez = jz*(1+β²)/(σD) - βuB/D なので、
	// ∫Ez dz = VH から、流路全体で同じ jz を求める
	if( AccMode == 'H' || AccMode == 'D' ){
		Sa= Sb= 0.;
		for( i=1; i<=Imax-1; i++ ){
			if( !InAcc( i ) ) continue;
			uc= 0.5*( uold[i] + uold[i+1] );
			B= Bext[i] + Bind[i];
			s= sigma[i];
			b= ( ne[i] > 0. ) ? s*B/( ne[i]*ECharge ) : 0.;
			D= 1. - a*b;
			if( fabs( D ) < 0.05 ){   // tanθ・β = 1 の付近は式が発散する
				if( !warned ){ fprintf( stderr, "警告: tanθ×β = %g が1に近いセルがあります (i=%d)。\n", a*b, i ); warned= 1; }
				D= ( D >= 0. ) ? 0.05 : -0.05;
			}
			Sa+= (1.+b*b)/(s*D)*dz;
			Sb+= b*uc*B/D*dz;
		}
		jzall= ( VHnow + Sb ) / Sa;
	}

	for( i=1; i<=Imax-1; i++ ){
		jz[i]= 0.;  Ey[i]= 0.;  Ez[i]= 0.;  beta[i]= 0.;
		if( !InAcc( i ) || AccMode == 'N' ) continue;

		uc= 0.5*( uold[i] + uold[i+1] );
		B= Bext[i] + Bind[i];   // セルの値を使う（端のセルで平均すると B が半分になり、そこだけ過大な電流が流れるため）
		s= sigma[i];
		b= ( ne[i] > 0. ) ? s*B/( ne[i]*ECharge ) : 0.;   // ホールパラメータ

		if( AccMode == 'F' ){
			jzz= 0.;
			Eyy= -Vnow / Channelheight;
			jyy= s*( Eyy + uc*B );
			Ezz= -b*jyy/s;
			D= 1.;
		}
		else{   // 'H' または 'D'
			D= 1. - a*b;
			if( fabs( D ) < 0.05 ) D= ( D >= 0. ) ? 0.05 : -0.05;
			jzz= jzall;
			Ezz= ( jzz*(1.+b*b)/s - b*uc*B ) / D;
			Eyy= -a*Ezz;
			jyy= s*( (Eyy + uc*B) - b*Ezz ) / (1.+b*b);
		}

		jy[i]+= jyy;  jz[i]= jzz;  Ey[i]= Eyy;  Ez[i]= Ezz;  beta[i]= b;

		// 集計（流路の断面積 × 格子幅 をかけて体積あたり → 全体へ）
		p= jyy*Eyy + jzz*Ezz;   // 電源から入る電力密度 j・E [W/m^3]
		Pin+= p*A*dz;
		Fz+= -jyy*B*A*dz;   // 推力 [N]
		Wlor+= -jyy*B*uc*A*dz;   // ガスを加速する仕事率 [W]
		Qjoule+= (jyy*jyy + jzz*jzz)/s*A*dz;   // ジュール熱 [W]
		IF+= fabs( jyy )*Channelwidth*dz;   // ファラデー型: 電極に流れる電流の合計 [A]（H, D型は下で上書き）
		VH+= Ezz*dz;   // 両端の電圧 ∫Ez dz [V]（ホール型・ダイアゴナル型では VH と同じになる）

		// ローレンツ力の項が陽解法で安定に解ける時間刻み（d(力)/du = σB²/D）
		coef= s*B*B/fabs( D ) / rhoold[i];
		if( 0.3/coef < dtMHD ) dtMHD= 0.3/coef;
	}	if( AccMode == 'H' || AccMode == 'D' ) IF= jzall*A;   // 電源の電流 [A]
}


// 加速機の性能を時間ごとに出力する
void OutputAcc( void )
{
	static int first= 1;
	FILE *fp;
	int io= Imax-2;
	double A= Channelheight * Channelwidth;

	fp= fopen( "Results_acc.dat", first ? "w" : "a" );
	if( first ){
		fprintf( fp, "# mode=%c V=%g VH=%g theta=%g B=%g start=%g end=%g\n", AccMode, AccV, AccVH, AccTheta, AccB, AccStart, AccEnd );
		fprintf( fp, "# Time[s]\tu_in[m/s]\tu_out[m/s]\tT_out[K]\tmassflux_out[kg/s]\tP_in[W]\tThrust[N]\tW_lorentz[W]\tQ_joule[W]\tEfficiency\tI_electrode[A]\tV_axial[V]\n" );
		first= 0;
	}
	fprintf( fp, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n",
		Time, uold[2], uold[io], Temp[io], rhoold[io]*uold[io]*A,
		Pin, Fz, Wlor, Qjoule, ( Pin != 0. ) ? Wlor/Pin : 0., IF, VH );
	fclose( fp );
}


// 速度などの分布を SnapStep ごとに snap_acc.dat に追記する（時間の推移を図にするため）
void OutputSnapshot( void )
{
	static double next= 0.;
	static int first= 1;
	FILE *fp;
	int i, step;

	if( Time < next ) return;
	next+= SnapStep;
	fp= fopen( "snap_acc.dat", first ? "w" : "a" );
	if( first ){
		fprintf( fp, "# Time[s]\tz[m]\tu[m/s]\tT[K]\tp[Pa]\trho[kg/m^3]\n" );
		first= 0;
	}
	step= ( Imax > 1000 ) ? Imax/1000 : 1;   // 格子を細かくしても、ファイルの大きさを同じくらいにする
	for( i=1; i<=Imax-1; i+= step ){
		fprintf( fp, "%e\t%e\t%e\t%e\t%e\t%e\n", Time, (double)(i-1)*dz, 0.5*(uold[i]+uold[i+1]), Temp[i], Pressure[i], rhoold[i] );
	}
	fprintf( fp, "\n" );
	fclose( fp );
}


// 計算の最後に、流路全体の分布を出力する
void OutputAccProfile( void )
{
	FILE *fp;
	int i;

	fp= fopen( "profile_acc.dat", "w" );
	fprintf( fp, "# z[m]\tu[m/s]\tT[K]\tp[Pa]\trho[kg/m^3]\tsigma[S/m]\tne[m^-3]\tbeta\tB[T]\tjy[A/m^2]\tjz[A/m^2]\tEy[V/m]\tEz[V/m]\n" );
	for( i=1; i<=Imax-1; i++ ){
		fprintf( fp, "%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\t%e\n",
			(double)(i-1)*dz, 0.5*(uold[i]+uold[i+1]), Temp[i], Pressure[i], rhoold[i], sigma[i], ne[i], beta[i],
			Bext[i], jy[i], jz[i], Ey[i], Ez[i] );
	}
	fclose( fp );
}
