#include "../dxdt.h"



int rhs( realtype t, N_Vector y, N_Vector ydot, N_Vector resid, void *f_data ) {

	struct mData *data = ( struct mData * ) f_data;

	realtype A_myo , A_myo_infty , Am1 , Am2 , Am3 , Amref1 , Amref2 , Amref3 , B , B_process1 , B_process2 , B_process3 , CO , C_A1 , C_A2 , C_ADIPOSE , C_ADIPOSE_0 , C_AKIDNEY , C_BONE , C_BONE_0 , C_GUT , C_GUT_0 , C_LIVER , C_LIVER_0 , C_MUSCLE , C_MUSCLE_0 , C_OTHER , C_OTHER_0 , C_PA , C_PV , C_SKIN , C_SKIN_0 , C_SV , C_SV_0 , C_VC , C_VKIDNEY , C_process1 , C_process2 , C_process3 , CaBf1 , CaBf2 , CaBf3 , CaBs1 , CaBs2 , CaBs3 , Ca_i , Cact0 , Cact1 , Cact2 , Cm1 , Cm2 , Cm3 , Cpass0 , Cpass1 , Ctone0 , Ctone1 , D0 , D_eff , FIN_LV , FIN_RV , FOUT_LV , FOUT_RV , FOUT_VC , F_1 , F_2 , F_BRAIN , F_K1 , F_K2 , F_K3 , F_K4 , F_MYOCARD , F_brain0 , F_myo0 , Fcollagen1 , Fcollagen2 , Fcollagen3 , Ftitin1 , Ftitin2 , Ftitin3 , GFR , GFR_bar , GFReq , H , H_0 , H_1 , K_D , K_Pi , K_T , KfL , Kse , L_hbare , L_sovr1 , L_sovr2 , L_sovr3 , L_thick , L_thin , Ls1 , Ls2 , Ls3 , Lsc1 , Lsc2 , Lsc3 , Lsref , MgADP , MgATP , Np1 , Np2 , Np3 , P1_R , P1i1 , P1i2 , P1i3 , P1o1 , P1o2 , P1o3 , P1w1 , P1w2 , P1w3 , P2_R , P2i1 , P2i2 , P2i3 , P2o1 , P2o2 , P2o3 , P2w1 , P2w2 , P2w3 , P3i1 , P3i2 , P3i3 , P3o1 , P3o2 , P3o3 , P3w1 , P3w2 , P3w3 , PConcollagen , PContitin , PExpcollagen , PExptitin , PI_i , P_A1 , P_A2 , P_ADIPOSE , P_AKIDNEY , P_BONE , P_CKIDNEY , P_GLOMER , P_LIVER , P_LV , P_MUSCLE , P_OTHER , P_PA , P_PORTAL , P_PV , P_RV , P_SKIN , P_SV , P_VC , P_bar , Pi , Pu1 , Pu2 , Pu3 , Q_in , Q_ra , Q_u0 , Q_urine , RA_ADIPOSE , RA_ADIPOSE_0 , RA_BONE , RA_BONE_0 , RA_LIVER1 , RA_LIVER1_0 , RA_LIVER2 , RA_LIVER2_0 , RA_MUSCLE , RA_MUSCLE_0 , RA_OTHER , RA_OTHER_0 , RA_SKIN , RA_SKIN_0 , RA_SPLANCHNIC , RA_SPLANCHNIC_0 , RA_STOMACH , RA_STOMACH_0 , RV_ADIPOSE , RV_BONE , RV_LIVER , RV_MUSCLE , RV_OTHER , RV_SKIN , R_A , R_AKIDNEY , R_GUT , R_K_a0 , R_K_afferent , R_K_efferent , R_PA , R_PV , R_VC , R_VKIDNEY , R_valve , SLcollagen , T_a_max , T_pass , T_total , Tm1 , Tm2 , Tm3 , TropReg1 , TropReg2 , TropReg3 , Tx1 , Tx2 , Tx3 , Ty1 , Ty2 , Ty3 , V_A1 , V_A2 , V_ADIPOSE , V_AKIDNEY , V_BONE , V_GUT , V_LIVER , V_LV , V_MUSCLE , V_OTHER , V_PA , V_PV , V_RV , V_SKIN , V_SV , V_VC , V_VKIDNEY , Va0 , Vm1 , Vm2 , Vm3 , VsA1 , VsA1_infty , VsA2 , VsA2_infty , VsSV , VsSV_infty , VsVC , VsVC_infty , Vw1 , Vw2 , Vw3 , a_BR , alph1 , alph2 , alph3 , alpha0 , alpha1 , alpha2 , alpha2b , alpha3 , alpha4 , b_BR , cosalpha1 , cosalpha2 , cosalpha3 , dLsc1 , dLsc2 , dLsc3 , dPf , dXdT , delta0_BR , delta_BR , dr , ep , ep_bar , epsf1 , epsf2 , epsf3 , f0_BR , f1 , f2 , f_BR , f_SN , f_alpha0i1 , f_alpha0i2 , f_alpha0i3 , f_alpha0o1 , f_alpha0o2 , f_alpha0o3 , f_alpha1i1 , f_alpha1i2 , f_alpha1i3 , f_alpha1o1 , f_alpha1o2 , f_alpha1o3 , f_alpha2i1 , f_alpha2i2 , f_alpha2i3 , f_alpha2o1 , f_alpha2o2 , f_alpha2o3 , f_alpha3i1 , f_alpha3i2 , f_alpha3i3 , f_alpha3o1 , f_alpha3o2 , f_alpha3o3 , f_alphai1 , f_alphai2 , f_alphai3 , f_alphao1 , f_alphao2 , f_alphao3 , g , g1 , g2 , gamma_A , gamma_V , k1 , k1i , k2 , k2i , k3 , k3i , k_1 , k_1i , k_2 , k_2i , kb , kbi , kf , kfi , kn_p , kn_pT1 , kn_pT2 , kn_pT3 , koffH , koffL , kon , kp_n , kp_nT1 , kp_nT2 , kp_nT3 , kstiff1 , kstiff2 , n_perm , perm50 , permtot1 , permtot2 , permtot3 , permtot_p_n1 , permtot_p_n2 , permtot_p_n3 , phi_A2 , phi_R , phi_R_inf , phi_SN , phi_SN_bar , pii , ptrans1 , ptrans3 , s3 , s_BR , sigmaact1 , sigmaact2 , sigmaact3 , sigmaf1 , sigmaf2 , sigmaf3 , sigmapas , sigmapas1 , sigmapas2 , sigmapas3 , sinalpha1 , sinalpha2 , sinalpha3 , sov_thick1 , sov_thick2 , sov_thick3 , sov_thin1 , sov_thin2 , sov_thin3 , sovr_cle1 , sovr_cle2 , sovr_cle3 , sovr_ze1 , sovr_ze2 , sovr_ze3 , t_10 , tau_A2 , tau_CO , tau_GFR , tau_P , tau_RENIN , tau_afferent1 , tau_afferent2 , tau_cA , tau_cV , tau_strain , theta , theta_f , xm1 , xm2 , xm3 , ym , z1 , z2 , z3 ;
	realtype *stateVars;
	realtype *ydots;

	realtype *resids;
	realtype	dEqs[76];

	stateVars = NV_DATA_S(y);
	ydots = NV_DATA_S(ydot);

	resids = NV_DATA_S(resid);
	/*load CaT*/
	/*/*Parameters*/
	/*Heart rate settings*/
	H_0 =data->p[0]; /*1/sec;*/
	H_1 =data->p[1]; /*1/sec;*/
	/*Sympathetic and RAS control parametres*/
	alpha1 =data->p[2]; /*sympathetic control of compliance*/
	alpha2 =data->p[3]; /*sympathetic control of arterial resistance*/
	alpha3 =data->p[4]; /*angiotensin II control of compliance*/
	alpha4 =data->p[5]; /*antiotensin II control of arterial resistance*/
	/*Constant resistances*/
	RV_MUSCLE =data->p[6]; /*mmHg*sec/ml*/
	RV_BONE =data->p[7]; /*mmHg*sec/ml*/
	RV_SKIN =data->p[8]; /*mmHg*sec/ml*/
	RV_ADIPOSE =data->p[9]; /*mmHg*sec/ml*/
	RV_OTHER =data->p[10]; /*mmHg*sec/ml*/
	RV_LIVER =data->p[11]; /*mmHg*sec/ml*/
	R_A =data->p[12]; /*mmHg*sec/ml*/
	R_VC =data->p[13]; /*mmHg*sec/ml*/
	R_PA =data->p[14]; /*mmHg*sec/ml*/
	R_PV =data->p[15]; /*mmHg*sec/ml*/
	R_valve =data->p[16]; /*mmHg*sec/ml*/
	/*Variable resistance parameters*/
	RA_MUSCLE_0 =data->p[17]; /*mmHg*sec/ml*/
	RA_BONE_0 =data->p[18]; /*mmHg*sec/ml*/
	RA_SKIN_0 =data->p[19]; /*mmHg*sec/ml*/
	RA_ADIPOSE_0 =data->p[20]; /*mmHg*sec/ml*/
	RA_OTHER_0  =data->p[21]; /*mmHg*sec/ml*/
	RA_STOMACH_0 =data->p[22]; /*mmHg*sec/ml*/
	RA_SPLANCHNIC_0 =data->p[23]; /*mmHg*sec/ml*/
	RA_LIVER1_0 =data->p[24]; /*mmHg*sec/ml*/
	RA_LIVER2_0 =data->p[25]; /*mmHg*sec/ml*/
	/*Constant compliances:*/
	C_A1 =data->p[26]; /*ml/mmHg*/
	C_A2 =data->p[27]; /*ml/mmHg*/
	C_VC =data->p[28]; /*ml/mmHg*/
	C_PA =data->p[29]; /*ml/mmHg*/
	C_PV =data->p[30]; /*ml/mmHg*/
	/*Variables compliances:*/
	C_MUSCLE_0 =data->p[31]; /*ml/mmHg*/
	C_BONE_0 =data->p[32]; /*ml/mmHg*/
	C_SKIN_0 =data->p[33]; /*ml/mmHg*/
	C_ADIPOSE_0 =data->p[34]; /*ml/mmHg*/
	C_OTHER_0 =data->p[35]; /*ml/mmHg*/
	C_GUT_0  =data->p[36]; /*ml/mmHg*/
	C_LIVER_0 =data->p[37]; /*ml/mmHg*/
	C_SV_0 =data->p[38]; /*ml/mmHg*/
	/*Vascular mechanics parameters*/
	gamma_A =data->p[39];
	gamma_V =data->p[40];
	tau_cA  =data->p[41]; /*sec*/
	tau_cV  =data->p[42]; /*sec*/
	/*MYOCARD blood flow PARAMETERS*/
	F_myo0 =data->p[43]; /*ml/sec*/
	/*BRAIN blood flow  PARAMETERS*/
	F_brain0 =data->p[44]; /*ml/sec*/
	/*KIDNEY blood flow PARAMETERS*/
	Q_in =data->p[45]; /*ml/sec;*/
	R_K_efferent =data->p[46]; /*mmHg*sec/ml*/
	R_K_a0 =data->p[47]; /*mmHg*sec/ml*/
	R_AKIDNEY =data->p[48]; /*mmHg*sec/ml*/
	R_VKIDNEY =data->p[49]; /*mmHg*sec/ml*/
	C_AKIDNEY =data->p[50]; /*ml/mmHg*/
	C_VKIDNEY =data->p[51]; /*ml/mmHg*/
	PI_i =data->p[52]; /*mmHg*/
	tau_afferent1 =data->p[53]; /*sec*/
	tau_afferent2 =data->p[54]; /*sec*/
	tau_GFR =data->p[55]; /*sec*/
	D0 =data->p[56]; /*micron*/
	Q_ra =data->p[57]; /*ml/sec;*/
	KfL =data->p[58]; /*ml/sec/mmHg*/
	Cpass0 =data->p[59]; /*mmHg*micron*/
	Cpass1 =data->p[60];
	Cact0 =data->p[61]; /*mmHg*micron*/
	Cact1 =data->p[62];
	Cact2 =data->p[63];
	Ctone0 =data->p[64]; /*1/mmHg/micron*/
	Ctone1 =data->p[65];
	Q_u0 =data->p[66]; /*ml/sec*/
	/*BARO AFFERENT PARAMETERS*/
	Va0 =data->p[67]; /*ml*/
	tau_strain =data->p[68]; /*sec*/
	a_BR =data->p[69]; /*1/sec*/
	b_BR =data->p[70]; /*1/sec*/
	f0_BR =data->p[71]; /*1/sec*/
	delta0_BR =data->p[72];
	/*AUTONOMIC model PARAMETERS*/
	f_SN =data->p[73]; /*1/sec*/
	t_10 =data->p[74]; /*sec*/
	/*RENIN and ANGIOTENSIN PARAMETERS*/
	tau_RENIN =data->p[75]; /*sec*/
	tau_A2 =data->p[76]; /*sec*/
	tau_P =data->p[77]; /*sec*/
	P1_R =data->p[78]; /*mmHg*/
	P2_R  =data->p[79]; /*mmHg*/
	g =data->p[80]; /*mmHg*/
	/*Cardiac output averaging parameter*/
	tau_CO =data->p[81];
	/*Triseg and myocyte parameters*/
	Vw1 =data->p[82];
	Vw2 =data->p[83];
	Vw3 =data->p[84];
	Amref1 =data->p[85];
	Amref2 =data->p[86];
	Amref3 =data->p[87];
	Lsref =data->p[88];
	sigmapas =data->p[89];
	PContitin =data->p[90];
	PExptitin =data->p[91];
	SLcollagen =data->p[92];
	PConcollagen =data->p[93];
	PExpcollagen =data->p[94];
	B =data->p[95];
	Kse =data->p[96];
	/*/*XB parameters*/
	MgATP =data->p[97];
	MgADP =data->p[98];
	Pi =data->p[99];
	/*Ca binding to troponin C*/
	kon =data->p[100];   /* (uM-1 s-1)*/
	koffL =data->p[101]; /* (s-1)*/
	koffH =data->p[102];  /* (s-1)*/
	perm50 =data->p[103];
	n_perm =data->p[104];
	kn_p =data->p[105]; /* (s-1)*/
	kp_n =data->p[106]; /* (s-1)*/
	/*Sarcomere geometry (um)*/
	L_thick =data->p[107];
	L_hbare =data->p[108];
	L_thin =data->p[109];
	dr =data->p[110]; /*um*/
	K_Pi =data->p[111];
	K_T =data->p[112];
	K_D =data->p[113];
	kfi =data->p[114]; /**/
	kbi =data->p[115];
	k1i =data->p[116];/**/
	k_1i =data->p[117];/**/
	k2i =data->p[118];
	k_2i =data->p[119];
	k3i=data->p[120];/**/
	alph1 =data->p[121];
	alph2 =data->p[122];
	alph3 =data->p[123];
	s3 =data->p[124];
	kstiff1 =data->p[125]; /*mN per mm2 --> 1 kPa --> 7.5 mmHg*/
	kstiff2 =data->p[126]; /*mN per mm2 --> 1 kPa --> 7.5 mmHg*/
	
	f1 = (Pi/K_Pi)/(1.0 +Pi/K_Pi);f2 =1.0/(1.0 +Pi/K_Pi);
	g1 = (MgADP/K_D)/(1.0 +MgADP/K_D +MgATP/K_T);
	g2 = (MgATP/K_T)/(1.0 +MgATP/K_T +MgADP/K_D);
	kf =kfi;
	kb =kbi*f1;
	k1 =k1i*f2;/**/
	k_1 =k_1i;/**/
	k2 =k2i;
	k_2 =k_2i*g1;
	k3 =k3i*g2;/**/
	
	/*/*Inputs*/
	pii =data->u[0];
	
	/*/*Variables*/
	theta     =stateVars[0];
	CO        =stateVars[1];
	V_MUSCLE  =stateVars[2];
	V_BONE    =stateVars[3];
	V_SKIN    =stateVars[4];
	V_ADIPOSE =stateVars[5];
	V_OTHER   =stateVars[6];
	V_GUT     =stateVars[7];
	V_LIVER   =stateVars[8];
	VsA1      =stateVars[9];
	VsA2      =stateVars[10];
	V_A1      =stateVars[11];
	V_A2      =stateVars[12];
	V_SV      =stateVars[13];
	VsSV      =stateVars[14];
	V_VC      =stateVars[15];
	VsVC      =stateVars[16];
	V_PA      =stateVars[17];
	V_PV      =stateVars[18];
	V_LV      =stateVars[19];
	V_RV      =stateVars[20];
	V_VKIDNEY =stateVars[21];
	V_AKIDNEY =stateVars[22];
	A_myo     =stateVars[23];
	D_eff     =stateVars[24];
	GFR_bar   =stateVars[25];
	ep_bar    =stateVars[26];
	s_BR      =stateVars[27];
	phi_SN    =stateVars[28];
	phi_SN_bar =stateVars[29];
	phi_R     =stateVars[30];
	phi_A2    =stateVars[31];
	P_bar     =stateVars[32];
	xm1       =stateVars[33];
	xm2       =stateVars[34];
	xm3       =stateVars[35];
	ym        =stateVars[36];
	Lsc1      =stateVars[37];
	Lsc2      =stateVars[38];
	Lsc3      =stateVars[39];
	
	P1o1 =stateVars[40];
	P1i1 =stateVars[41];
	P1w1 =stateVars[42];
	P2o1 =stateVars[43];
	P2i1 =stateVars[44];
	P2w1 =stateVars[45];
	P3o1 =stateVars[46];
	P3i1 =stateVars[47];
	P3w1 =stateVars[48];
	Np1=stateVars[49];
	CaBs1 =stateVars[50];
	CaBf1 =stateVars[51];
	
	P1o2 =stateVars[52];
	P1i2 =stateVars[53];
	P1w2 =stateVars[54];
	P2o2 =stateVars[55];
	P2i2 =stateVars[56];
	P2w2 =stateVars[57];
	P3o2 =stateVars[58];
	P3i2 =stateVars[59];
	P3w2 =stateVars[60];
	Np2=stateVars[61];
	CaBs2 =stateVars[62];
	CaBf2 =stateVars[63];
	
	P1o3 =stateVars[64];
	P1i3 =stateVars[65];
	P1w3 =stateVars[66];
	P2o3 =stateVars[67];
	P2i3 =stateVars[68];
	P2w3 =stateVars[69];
	P3o3 =stateVars[70];
	P3i3 =stateVars[71];
	P3w3 =stateVars[72];
	Np3 =stateVars[73];
	CaBs3 =stateVars[74];
	CaBf3 =stateVars[75];
	
	/*Governing equations*/
	
	/*dXdT = zeros(43,1);*/
	
	/*--------------------------------------------*/
	/*Effects of RAS and SN on capacitances and resistances*/
	C_MUSCLE =C_MUSCLE_0 / ( (1 +alpha1*phi_SN_bar)*(1 +alpha3*phi_A2) ) ;
	C_BONE =C_BONE_0 / ( (1 +alpha1*phi_SN_bar)*(1 +alpha3*phi_A2) ) ;
	C_SKIN =C_SKIN_0 / ( (1 +alpha1*phi_SN_bar)*(1 +alpha3*phi_A2) ) ;
	C_ADIPOSE =C_ADIPOSE_0 / ( (1 +alpha1*phi_SN_bar)*(1 +alpha3*phi_A2) ) ;
	C_OTHER =C_OTHER_0 / ( (1 +alpha1*phi_SN_bar)*(1 +alpha3*phi_A2) ) ;
	C_GUT =C_GUT_0 / ( (1 +alpha1*phi_SN_bar)*(1 +alpha3*phi_A2) ) ;
	C_LIVER =C_LIVER_0 / ( (1 +alpha1*phi_SN_bar)*(1 +alpha3*phi_A2) ) ;
	C_SV =C_SV_0 / ( (1 +alpha1*phi_SN_bar)*(1 +alpha3*phi_A2) )  ;
	
	RA_MUSCLE =RA_MUSCLE_0 * (1 +alpha2*phi_SN_bar)*(1 +alpha4*phi_A2) ;
	RA_BONE =RA_BONE_0 * (1 +alpha2*phi_SN_bar)*(1 +alpha4*phi_A2) ;
	RA_SKIN =RA_SKIN_0 * (1 +alpha2*phi_SN_bar)*(1 +alpha4*phi_A2) ;
	RA_ADIPOSE =RA_ADIPOSE_0 * (1 +alpha2*phi_SN_bar)*(1 +alpha4*phi_A2) ;
	RA_OTHER =RA_OTHER_0 * (1 +alpha2*phi_SN_bar)*(1 +alpha4*phi_A2) ;
	RA_STOMACH =RA_STOMACH_0 * (1 +alpha2*phi_SN_bar)*(1 +alpha4*phi_A2) ;
	RA_SPLANCHNIC =RA_SPLANCHNIC_0 * (1 +alpha2*phi_SN_bar)*(1 +alpha4*phi_A2) ;
	RA_LIVER1 =RA_LIVER1_0 * (1 +alpha2*phi_SN_bar)*(1 +alpha4*phi_A2) ;
	RA_LIVER2 =RA_LIVER2_0 * (1 +alpha2*phi_SN_bar)*(1 +alpha4*phi_A2) ;
	R_GUT =RA_STOMACH*RA_SPLANCHNIC/(RA_STOMACH+RA_SPLANCHNIC);
	/*--------------------------------------------*/
	
	/*Pulmonary Pressures*/
	P_PA =V_PA/C_PA;
	P_PV =V_PV/C_PV;
	/*Aortic Pressures*/
	P_A1 = (V_A1 -VsA1)/C_A1;
	P_A2 = (V_A2 -VsA2)/C_A2;
	/*Vena cava and systemic venous pressures*/
	P_VC = (V_VC -VsVC)/C_VC;
	P_SV = (V_SV -VsSV)/C_SV;
	
	/*Effects of SN on heart rate (and contractility)*/
	H =H_0 +H_1*(phi_SN_bar -0.25 );
	dEqs[0] =H;
	/*theta_f = mod(theta,1);*/
	/*theta_f = (atan( tan(pii*(theta-0.495)) ) + 3/2)/pii;*/
	theta_f =theta -floor(theta);
	
	/*---------------------------------------------------------------------*/
	/*Triseg heart model (Lumens et al.)*/
	Ca_i =interpolate( &data->u[1], &data->u[203],202,theta_f,1 );
	/*Ca_i = interp1q(beat_f,Ca_f,theta_f);*/
	/*ventricular mechanics*/
	Vm1 = (pii/6)*xm1*(pow(xm1,2) +3*pow(ym,2));
	Vm2 = (pii/6)*xm2*(pow(xm2,2) +3*pow(ym,2));
	Vm3 = (pii/6)*xm3*(pow(xm3,2) +3*pow(ym,2));
	Am1 =pii*(pow(xm1,2) +pow(ym,2));
	Am2 =pii*(pow(xm2,2) +pow(ym,2));
	Am3 =pii*(pow(xm3,2) +pow(ym,2));
	Cm1 =2*xm1/(pow(xm1,2) +pow(ym,2));
	Cm2 =2*xm2/(pow(xm2,2) +pow(ym,2));
	Cm3 =2*xm3/(pow(xm3,2) +pow(ym,2));
	z1 =3*Cm1*Vw1/(2.0*Am1);
	z2 =3*Cm2*Vw2/(2.0*Am2);
	z3 =3*Cm3*Vw3/(2.0*Am3);
	
	epsf1 =0.5*log(Am1/Amref1) -0.083333*pow(z1,2) -0.019*pow(z1,4);
	epsf2 =0.5*log(Am2/Amref2) -0.083333*pow(z2,2) -0.019*pow(z2,4);
	epsf3 =0.5*log(Am3/Amref3) -0.083333*pow(z3,2) -0.019*pow(z3,4);
	Ls1 =Lsref*exp(epsf1);Ls2 =Lsref*exp(epsf2);Ls3 =Lsref*exp(epsf3);
	
	/*Titin force*/
	if (Lsc1 >Lsref){
	Ftitin1 =PContitin*(exp(PExptitin*(Lsc1 -Lsref)) -1.0);
	} else {
	Ftitin1 =0;
	}
	if (Lsc2 >Lsref){
	Ftitin2 =PContitin*(exp(PExptitin*(Lsc2 -Lsref)) -1.0);
	} else {
	Ftitin2 =0;
	}
	if (Lsc3 >Lsref){
	Ftitin3 =PContitin*(exp(PExptitin*(Lsc3 -Lsref)) -1.0);
	} else {
	Ftitin3 =0;
	}
	/*Collagen force*/
	if (Lsc1 >SLcollagen){
	Fcollagen1 =PConcollagen*(exp(PExpcollagen*(Lsc1 -SLcollagen)) -1.0);
	} else {
	Fcollagen1 =0;
	}
	if (Lsc2 >SLcollagen){
	Fcollagen2 =PConcollagen*(exp(PExpcollagen*(Lsc2 -SLcollagen)) -1.0);
	} else {
	Fcollagen2 =0;
	}
	if (Lsc3 >SLcollagen){
	Fcollagen3 =PConcollagen*(exp(PExpcollagen*(Lsc3 -SLcollagen)) -1.0);
	} else {
	Fcollagen3 =0;
	}
	/*Total passive forces*/
	sigmapas1 =sigmapas*(Ftitin1 +Fcollagen1);
	sigmapas2 =sigmapas*(Ftitin2 +Fcollagen2);
	sigmapas3 =sigmapas*(Ftitin3 +Fcollagen3);
	/*Total forces*/
	sigmaf1 =Kse*(Ls1 -Lsc1);
	sigmaf2 =Kse*(Ls2 -Lsc2);
	sigmaf3 =Kse*(Ls3 -Lsc3);
	
	/*equilibrium of forces at junction circle*/
	Tm1 = (Vw1*sigmaf1/(2*Am1))*(1.0 +pow(z1,2)/3.0 +pow(z1,4)/5.0);
	Tm2 = (Vw2*sigmaf2/(2*Am2))*(1.0 +pow(z2,2)/3.0 +pow(z2,4)/5.0);
	Tm3 = (Vw3*sigmaf3/(2*Am3))*(1.0 +pow(z3,2)/3.0 +pow(z3,4)/5.0);
	sinalpha1 =2*xm1*ym/(pow(xm1,2) +pow(ym,2));
	sinalpha2 =2*xm2*ym/(pow(xm2,2) +pow(ym,2));
	sinalpha3 =2*xm3*ym/(pow(xm3,2) +pow(ym,2));
	cosalpha1 = (-pow(xm1,2) +pow(ym,2))/(pow(xm1,2) +pow(ym,2));
	cosalpha2 = (-pow(xm2,2) +pow(ym,2))/(pow(xm2,2) +pow(ym,2));
	cosalpha3 = (-pow(xm3,2) +pow(ym,2))/(pow(xm3,2) +pow(ym,2));
	Tx1 =Tm1*sinalpha1;
	Tx2 =Tm2*sinalpha2;
	Tx3 =Tm3*sinalpha3;
	Ty1 =Tm1*cosalpha1;
	Ty2 =Tm2*cosalpha2;
	Ty3 =Tm3*cosalpha3;
	
	/*ventricular pressure*/
	ptrans1 =2*Tx1/ym;
	ptrans3 =2*Tx3/ym;
	P_LV = -ptrans1;
	P_RV =ptrans3;
	
	/*---------------------------------------------------------------------*/
	if ((P_PV -P_LV) >0) {
	FIN_LV  = (P_PV -P_LV)/R_valve;
	} else {
	FIN_LV  =0;
	}
	if ((P_LV -P_A1) >0) {
	FOUT_LV = (P_LV -P_A1)/R_valve/1.0;
	} else {
	FOUT_LV =0;
	}
	
	if ((P_VC -P_RV) >0) {
	FIN_RV  = (P_VC -P_RV)/R_valve;
	} else {
	FIN_RV  =0;
	}
	if ((P_RV -P_PA) >0) {
	FOUT_RV = (P_RV -P_PA)/(R_valve+R_PA);
	} else {
	FOUT_RV =0;
	}
	/*Ventricle volumes*/
	dEqs[19]   =FIN_LV -FOUT_LV;
	dEqs[20]   =FIN_RV -FOUT_RV;
	/*Lung volumes*/
	dEqs[17] =FOUT_RV - (P_PA -P_PV)/R_PV;
	dEqs[18] = (P_PA -P_PV)/R_PV -FIN_LV;
	
	/*--------------------------------------------*/
	/*KIDNEY blood flow model equations*/
	R_K_afferent =R_K_a0*pow(D0/D_eff,4);
	P_AKIDNEY =V_AKIDNEY/C_AKIDNEY;
	P_CKIDNEY =V_VKIDNEY/C_VKIDNEY;
	F_K1 = (P_A2-P_AKIDNEY)/R_AKIDNEY;
	F_K2 = (P_AKIDNEY -P_CKIDNEY)/(R_K_afferent +R_K_efferent);
	F_K4 = (P_CKIDNEY -P_SV)/R_VKIDNEY;
	P_GLOMER =P_AKIDNEY -F_K2*R_K_afferent;
	dPf =P_GLOMER -PI_i -P_CKIDNEY;
	GFReq =F_K2*dPf/(P_GLOMER -P_CKIDNEY);
	GFR =GFReq*(1.0 -exp(-(exp(KfL*dPf/GFReq)-1.0)));
	if (GFR_bar>Q_ra){
	Q_urine =GFR_bar-Q_ra;
	} else {
	Q_urine =0;
	}
	
	F_K3 =F_K2 -0*Q_urine;
	T_pass  =Cpass0*exp(Cpass1*(D_eff/D0 -1) );
	T_a_max =Cact0*exp( -pow((D_eff/D0-Cact1)/Cact2,2) );
	T_total =T_pass +A_myo*T_a_max;
	A_myo_infty =1.0/(1.0 +exp(-Ctone0*T_total +Ctone1 -0*(Q_urine/Q_u0) +0.25 -phi_SN_bar ));
	dEqs[22] =F_K1 -F_K2;
	dEqs[21] =F_K3 -F_K4;
	dEqs[23] = (A_myo_infty -A_myo)/tau_afferent1;
	dEqs[24] = (P_AKIDNEY*D_eff/2.0 -T_total)/(tau_afferent2*P_AKIDNEY);
	dEqs[25] = (GFR -GFR_bar)/tau_GFR;
	/*--------------------------------------------*/
	
	/*GUT AND LIVER*/
	P_PORTAL  =V_GUT /C_GUT;
	P_LIVER   =V_LIVER /C_LIVER;
	P_MUSCLE  =V_MUSCLE/C_MUSCLE;
	P_BONE    =V_BONE/C_BONE;
	P_SKIN    =V_SKIN/C_SKIN;
	P_ADIPOSE =V_ADIPOSE/C_ADIPOSE;
	P_OTHER   =V_OTHER/C_OTHER;
	dEqs[7]  = (P_A2 -P_PORTAL)/R_GUT - (P_PORTAL-P_LIVER)/RA_LIVER1;
	dEqs[8] = (P_PORTAL-P_LIVER)/RA_LIVER1 + (P_A2-P_LIVER)/RA_LIVER2 - (P_LIVER-P_SV)/RV_LIVER;
	F_1 =F_K1 + (P_A2 -P_MUSCLE)/RA_MUSCLE + (P_A2 -P_BONE)/RA_BONE + (P_A2 -P_SKIN)/RA_SKIN + (P_A2 -P_ADIPOSE)/RA_ADIPOSE + (P_A2 -P_OTHER)/RA_OTHER + (P_A2 -P_PORTAL)/R_GUT + (P_A2-P_LIVER)/RA_LIVER2;
	F_2 =F_K4 + (P_MUSCLE -P_SV)/RV_MUSCLE  + (P_BONE -P_SV)/RV_BONE + (P_SKIN -P_SV)/RV_SKIN + (P_ADIPOSE -P_SV)/RV_ADIPOSE + (P_OTHER -P_SV)/RV_OTHER  + (P_LIVER-P_SV)/RV_LIVER;
	
	/*MYOCARDIUM flow*/
	F_MYOCARD =F_myo0*(H/H_0);
	/*BRAIN flow*/
	F_BRAIN =F_brain0;
	/*ORGANS: MUSCLE, BONE, SKIN, ADIPOSE, and OTHER*/
	dEqs[2]  = (P_A2 -P_MUSCLE)/RA_MUSCLE - (P_MUSCLE -P_SV)/RV_MUSCLE;
	dEqs[3]  = (P_A2 -P_BONE)/RA_BONE - (P_BONE -P_SV)/RV_BONE;
	dEqs[4]  = (P_A2 -P_SKIN)/RA_SKIN - (P_SKIN -P_SV)/RV_SKIN;
	dEqs[5]  = (P_A2 -P_ADIPOSE)/RA_ADIPOSE - (P_ADIPOSE -P_SV)/RV_ADIPOSE;
	dEqs[6]  = (P_A2 -P_OTHER)/RA_OTHER - (P_OTHER -P_SV)/RV_OTHER;
	/*AORTA*/
	VsA1_infty =gamma_A*V_A1;
	VsA2_infty =gamma_A*V_A2;
	dEqs[9] = (VsA1_infty -VsA1)/tau_cA;
	dEqs[10] = (VsA2_infty -VsA2)/tau_cA;
	dEqs[11] =FOUT_LV -F_MYOCARD -F_BRAIN - (P_A1 -P_A2)/R_A;
	dEqs[12] = (P_A1 -P_A2)/R_A -F_1;
	/*SYSTEMIC VEINS*/
	VsSV_infty =gamma_V*V_SV;
	dEqs[14] = (VsSV_infty -VsSV)/tau_cV;
	dEqs[13] =F_2 - (P_SV -P_VC)/R_VC +0*Q_in;
	/*VENA CAVA*/
	VsVC_infty =gamma_V*V_VC;
	dEqs[16] = (VsVC_infty -VsVC)/tau_cV;
	FOUT_VC =FIN_RV -F_BRAIN -F_MYOCARD;
	dEqs[15] = (P_SV -P_VC)/R_VC -FOUT_VC;
	
	/*--------------------------------------------*/
	/*BARO AFFERENT model equations*/
	ep =sqrt(V_A1/Va0);
	dEqs[26] = (ep -ep_bar)/tau_strain;
	if (ep-ep_bar>0) {
	delta_BR =ep-ep_bar;
	} else {
	delta_BR =0;
	}
	dEqs[27] =a_BR*(1.0 -s_BR) -b_BR*s_BR*delta_BR/(delta_BR +delta0_BR);
	f_BR =f0_BR*s_BR*delta_BR/(delta_BR +delta0_BR);
	/*--------------------------------------------*/
	
	/*--------------------------------------------*/
	/*AUTONOMIC model equations*/
	dEqs[28] = (f_SN*(1-phi_SN) -f_BR*phi_SN);
	dEqs[29] =1*(phi_SN -phi_SN_bar)/t_10;
	/*--------------------------------------------*/
	
	/*--------------------------------------------*/
	/*RENIN and ANGIOTENSIN model equations*/
	phi_R_inf =0.5*(1.0 -tanh( (P_AKIDNEY -g*phi_SN_bar -P1_R)/P2_R ) );
	dEqs[30] =1*(phi_R_inf -phi_R)/tau_RENIN;
	dEqs[31] = (phi_R -phi_A2)/tau_A2;
	dEqs[32] = (P_A2 -P_bar)/tau_P;
	/*--------------------------------------------*/
	
	/*--------------------------------------------*/
	/*TriSeg*/
	dEqs[33] =1*(-V_LV -0.5*Vw1 -0.5*Vw2 +Vm2 -Vm1); /*xm1*/
	dEqs[34] = +1*(Tx1 +Tx2 +Tx3); /*xm2*/
	dEqs[35] =1*(V_RV +0.5*Vw3 +0.5*Vw2 +Vm2 -Vm3); /*xm3*/
	dEqs[36] = +1*(Ty1 +Ty2 +Ty3); /*ym*/
	
	/*/*Myofiber Mechanics: Lsc1*/
	/*Thin filament activation rates*/
	/*Sarcomere geometry*/
	sovr_ze1 =min(L_thick*0.5,Lsc1*0.5);
	sovr_cle1 =max(Lsc1*0.5 - (Lsc1-L_thin),L_hbare*0.5);
	L_sovr1 =sovr_ze1 -sovr_cle1; /*Length of single overlap region*/
	
	/*Overlap fraction for thick filament*/
	sov_thick1 =L_sovr1*2/(L_thick -L_hbare);
	/*Overlap fraction for thin filament*/
	sov_thin1 =L_sovr1/L_thin;
	
	TropReg1 = (1-sov_thin1)*CaBs1 +sov_thin1*CaBf1;
	permtot1 =pow((1/(1+pow((perm50/TropReg1),n_perm))),0.5);
	permtot_p_n1 =min(100,1/permtot1);
	
	/*Rate constants governing the transition btw Permissive and Non*/
	kn_pT1 =kn_p*permtot1*1;
	kp_nT1 =kp_n*permtot_p_n1*1;
	
	/*Stretch-senstive rates*/
	f_alpha1o1 = (P1o1 -alph1*P1i1 +0.5*(alph1*alph1)*P1w1);
	f_alpha1i1 = (P1i1 -alph1*P1w1);
	
	alpha0 =alph1;
	f_alpha0o1 = (P2o1 +alpha0*P2i1 +0.5*alpha0*alpha0*P2w1);
	f_alpha0i1 = (P2i1 +alpha0*P2w1);
	
	f_alpha2o1 = (P2o1 -alph2*P2i1 +0.5*(alph2*alph2)*P2w1);
	f_alpha2i1 = (P2i1 -alph2*P2w1);
	
	alpha2b =0;
	f_alphao1 = (P3o1 +alpha2b*P3i1 +0.5*(alpha2b*alpha2b)*P3w1);
	f_alphai1 = (P3i1 +alpha2b*P3w1);
	
	f_alpha3o1 = (P3o1 +alph3*(s3*s3*P3o1 +2*s3*P3i1 +P3w1));
	f_alpha3i1 = (P3i1 +alph3*(s3*s3*P3i1 +2*s3*P3w1));
	
	/*Get active forces*/
	B_process1 =1*kstiff2*dr*(P3o1); /*mN * um per mm2*/
	C_process1 =1*kstiff1*(P2i1+P3i1); /*mN * um per mm2*/
	sigmaact1 =1*1*sov_thick1*(B_process1 +C_process1); /*mmHg * normalised force*/
	/*disp(F_active/sigmaunf)*/
	/*XB ODEs*/
	dLsc1 = (Kse*(Ls1 -Lsc1) -sigmapas1 -1*sigmaact1)/B;/**/
	Pu1 =1 -Np1 -P1o1 -P2o1 -P3o1;
	dEqs[40] =kf*Pu1   -kb*P1o1 -k1*f_alpha1o1 +k_1*f_alpha0o1;
	dEqs[41] =1*dLsc1*P1o1 -kb*P1i1 -k1*f_alpha1i1 +k_1*f_alpha0i1;
	dEqs[42] =2*dLsc1*P1i1 -kb*P1w1 -k1*P1w1 +k_1*P2w1;
	
	dEqs[43] =         -k_1*f_alpha0o1 -k2*f_alpha2o1 +k_2*f_alphao1 +k1*f_alpha1o1;
	dEqs[44] =1*dLsc1*P2o1 -k_1*f_alpha0i1 -k2*f_alpha2i1 +k_2*f_alphai1 +k1*f_alpha1i1;
	dEqs[45] =2*dLsc1*P2i1 -k_1*P2w1       -k2*P2w1 +k_2*P3w1 +k1*P1w1;
	
	dEqs[46] =         +k2*f_alpha2o1 -k_2*f_alphao1 -k3*f_alpha3o1;
	dEqs[47] =1*dLsc1*P3o1 +k2*f_alpha2i1 -k_2*f_alphai1 -k3*f_alpha3i1;
	dEqs[48] =2*dLsc1*P3i1 +k2*P2w1       -k_2*P3w1 -k3*P3w1;
	dEqs[49] = -kn_pT1*Np1 +kp_nT1*Pu1;
	dEqs[50] =kon*Ca_i*(1-CaBs1) -koffL*CaBs1;
	dEqs[51] =kon*Ca_i*(1-CaBf1) -koffH*CaBf1;
	/*/*Myofiber Mechanics: Lsc2*/
	/*Thin filament activation rates*/
	/*Sarcomere geometry*/
	sovr_ze2 =min(L_thick*0.5,Lsc2*0.5);
	sovr_cle2 =max(Lsc2*0.5 - (Lsc2-L_thin),L_hbare*0.5);
	L_sovr2 =sovr_ze2 -sovr_cle2; /*Length of single overlap region*/
	
	/*Overlap fraction for thick filament*/
	sov_thick2 =L_sovr2*2/(L_thick -L_hbare);
	/*Overlap fraction for thin filament*/
	sov_thin2 =L_sovr2/L_thin;
	
	TropReg2 = (1-sov_thin2)*CaBs2 +sov_thin2*CaBf2;
	permtot2 =pow((1/(1+pow((perm50/TropReg2),n_perm))),0.5);
	permtot_p_n2 =min(100,1/permtot2);
	
	/*Rate constants governing the transition btw Permissive and Non*/
	kn_pT2 =kn_p*permtot2*1;
	kp_nT2 =kp_n*permtot_p_n2*1;
	
	/*Stretch-senstive rates*/
	f_alpha1o2 = (P1o2 -alph1*P1i2 +0.5*(alph2*alph2)*P1w2);
	f_alpha1i2 = (P1i2 -alph1*P1w2);
	
	alpha0 =alph1;
	f_alpha0o2 = (P2o2 +alpha0*P2i2 +0.5*alpha0*alpha0*P2w2);
	f_alpha0i2 = (P2i2 +alpha0*P2w2);
	
	f_alpha2o2 = (P2o2 -alph2*P2i2 +0.5*(alph2*alph2)*P2w2);
	f_alpha2i2 = (P2i2 -alph2*P2w2);
	
	alpha2b =0;
	f_alphao2 = (P3o2 +alpha2b*P3i2 +0.5*(alpha2b*alpha2b)*P3w2);
	f_alphai2 = (P3i2 +alpha2b*P3w2);
	
	f_alpha3o2 = (P3o2 +alph3*(s3*s3*P3o2 +2*s3*P3i2 +P3w2));
	f_alpha3i2 = (P3i2 +alph3*(s3*s3*P3i2 +2*s3*P3w2));
	
	/*Get active forces*/
	B_process2 =1*kstiff2*dr*(P3o2); /*mN * um per mm2*/
	C_process2 =1*kstiff1*(P2i2+P3i2); /*mN * um per mm2*/
	sigmaact2 =1*1*sov_thick2*(B_process2 +C_process2); /*mmHg * normalised force*/
	/*disp(F_active/sigmaunf)*/
	/*XB ODEs*/
	dLsc2 = (Kse*(Ls2 -Lsc2) -sigmapas2 -1*sigmaact2)/B;/**/
	Pu2 =1 -Np2 -P1o2 -P2o2 -P3o2;
	dEqs[52] =kf*Pu2   -kb*P1o2 -k1*f_alpha1o2 +k_1*f_alpha0o2;
	dEqs[53] =1*dLsc2*P1o2 -kb*P1i2 -k1*f_alpha1i2 +k_1*f_alpha0i2;
	dEqs[54] =2*dLsc2*P1i2 -kb*P1w2 -k1*P1w2 +k_1*P2w2;
	
	dEqs[55] =         -k_1*f_alpha0o2 -k2*f_alpha2o2 +k_2*f_alphao2 +k1*f_alpha1o2;
	dEqs[56] =1*dLsc2*P2o2 -k_1*f_alpha0i2 -k2*f_alpha2i2 +k_2*f_alphai2 +k1*f_alpha1i2;
	dEqs[57] =2*dLsc2*P2i2 -k_1*P2w2       -k2*P2w2 +k_2*P3w2 +k1*P1w2;
	
	dEqs[58] =         +k2*f_alpha2o2 -k_2*f_alphao2 -k3*f_alpha3o2;
	dEqs[59] =1*dLsc2*P3o2 +k2*f_alpha2i2 -k_2*f_alphai2 -k3*f_alpha3i2;
	dEqs[60] =2*dLsc2*P3i2 +k2*P2w2       -k_2*P3w2 -k3*P3w2;
	dEqs[61] = -kn_pT2*Np2 +kp_nT2*Pu2;
	dEqs[62] =kon*Ca_i*(1-CaBs2) -koffL*CaBs2;
	dEqs[63] =kon*Ca_i*(1-CaBf2) -koffH*CaBf2;
	/*/*Myofiber Mechanics: Lsc3*/
	/*Sarcomere geometry*/
	sovr_ze3 =min(L_thick*0.5,Lsc3*0.5);
	sovr_cle3 =max(Lsc3*0.5 - (Lsc3-L_thin),L_hbare*0.5);
	L_sovr3 =sovr_ze3 -sovr_cle3; /*Length of single overlap region*/
	
	/*Overlap fraction for thick filament*/
	sov_thick3 =L_sovr3*2/(L_thick -L_hbare);
	/*Overlap fraction for thin filament*/
	sov_thin3 =L_sovr3/L_thin;
	TropReg3 = (1-sov_thin3)*CaBs3 +sov_thin3*CaBf3;
	permtot3 =pow((1/(1+pow((perm50/TropReg3),n_perm))),0.5);
	permtot_p_n3 =min(100,1/permtot3);
	
	/*Rate constants governing the transition btw Permissive and Non*/
	kn_pT3 =kn_p*permtot3*1;
	kp_nT3 =kp_n*permtot_p_n3*1;
	
	/*Stretch-senstive rates*/
	f_alpha1o3 = (P1o3 -alph1*P1i3 +0.5*(alph2*alph2)*P1w3);
	f_alpha1i3 = (P1i3 -alph1*P1w3);
	
	alpha0 =alph1;
	f_alpha0o3 = (P2o3 +alpha0*P2i3 +0.5*alpha0*alpha0*P2w3);
	f_alpha0i3 = (P2i3 +alpha0*P2w3);
	
	f_alpha2o3 = (P2o3 -alph2*P2i3 +0.5*(alph2*alph2)*P2w3);
	f_alpha2i3 = (P2i3 -alph2*P2w3);
	
	alpha2b =0;
	f_alphao3 = (P3o3 +alpha2b*P3i3 +0.5*(alpha2b*alpha2b)*P3w3);
	f_alphai3 = (P3i3 +alpha2b*P3w3);
	
	f_alpha3o3 = (P3o3 +alph3*(s3*s3*P3o3 +2*s3*P3i3 +P3w3));
	f_alpha3i3 = (P3i3 +alph3*(s3*s3*P3i3 +2*s3*P3w3));
	
	/*Get active forces*/
	B_process3 =1*kstiff2*dr*(P3o3); /*mN * um per mm2*/
	C_process3 =1*kstiff1*(P2i3+P3i3); /*mN * um per mm2*/
	sigmaact3 =1*1*sov_thick3*(B_process3 +C_process3); /*mmHg * normalised force*/
	/*XB ODEs*/
	dLsc3 = (Kse*(Ls3 -Lsc3) -sigmapas3 -1*sigmaact3)/B;/**/
	Pu3 =1 -Np3 -P1o3 -P2o3 -P3o3;
	dEqs[64] =kf*Pu3   -kb*P1o3 -k1*f_alpha1o3 +k_1*f_alpha0o3;
	dEqs[65] =1*dLsc3*P1o3 -kb*P1i3 -k1*f_alpha1i3 +k_1*f_alpha0i3;
	dEqs[66] =2*dLsc3*P1i3 -kb*P1w3 -k1*P1w3 +k_1*P2w3;
	
	dEqs[67] =         -k_1*f_alpha0o3 -k2*f_alpha2o3 +k_2*f_alphao3 +k1*f_alpha1o3;
	dEqs[68] =1*dLsc3*P2o3 -k_1*f_alpha0i3 -k2*f_alpha2i3 +k_2*f_alphai3 +k1*f_alpha1i3;
	dEqs[69] =2*dLsc3*P2i3 -k_1*P2w3       -k2*P2w3 +k_2*P3w3 +k1*P1w3;
	
	dEqs[70] =         +k2*f_alpha2o3 -k_2*f_alphao3 -k3*f_alpha3o3;
	dEqs[71] =1*dLsc3*P3o3 +k2*f_alpha2i3 -k_2*f_alphai3 -k3*f_alpha3i3;
	dEqs[72] =2*dLsc3*P3i3 +k2*P2w3       -k_2*P3w3 -k3*P3w3;
	dEqs[73] = -kn_pT3*Np3 +kp_nT3*Pu3;
	dEqs[74] =kon*Ca_i*(1-CaBs3) -koffL*CaBs3;
	dEqs[75] =kon*Ca_i*(1-CaBf3) -koffH*CaBf3;
	/*/**/
	dEqs[37] =dLsc1;
	dEqs[38] =dLsc2;
	dEqs[39] =dLsc3;
	
	/*--------------------------------------------*/
	/*Time-averaged cardiac output*/
	dEqs[1] = (FOUT_LV -CO)/tau_CO;
	
	

	resids[0] =  + 1 * ydots[0] - dEqs[0];
	resids[1] =  + 1 * ydots[1] - dEqs[1];
	resids[2] =  + 1 * ydots[2] - dEqs[2];
	resids[3] =  + 1 * ydots[3] - dEqs[3];
	resids[4] =  + 1 * ydots[4] - dEqs[4];
	resids[5] =  + 1 * ydots[5] - dEqs[5];
	resids[6] =  + 1 * ydots[6] - dEqs[6];
	resids[7] =  + 1 * ydots[7] - dEqs[7];
	resids[8] =  + 1 * ydots[8] - dEqs[8];
	resids[9] =  + 1 * ydots[9] - dEqs[9];
	resids[10] =  + 1 * ydots[10] - dEqs[10];
	resids[11] =  + 1 * ydots[11] - dEqs[11];
	resids[12] =  + 1 * ydots[12] - dEqs[12];
	resids[13] =  + 1 * ydots[13] - dEqs[13];
	resids[14] =  + 1 * ydots[14] - dEqs[14];
	resids[15] =  + 1 * ydots[15] - dEqs[15];
	resids[16] =  + 1 * ydots[16] - dEqs[16];
	resids[17] =  + 1 * ydots[17] - dEqs[17];
	resids[18] =  + 1 * ydots[18] - dEqs[18];
	resids[19] =  + 1 * ydots[19] - dEqs[19];
	resids[20] =  + 1 * ydots[20] - dEqs[20];
	resids[21] =  + 1 * ydots[21] - dEqs[21];
	resids[22] =  + 1 * ydots[22] - dEqs[22];
	resids[23] =  + 1 * ydots[23] - dEqs[23];
	resids[24] =  + 1 * ydots[24] - dEqs[24];
	resids[25] =  + 1 * ydots[25] - dEqs[25];
	resids[26] =  + 1 * ydots[26] - dEqs[26];
	resids[27] =  + 1 * ydots[27] - dEqs[27];
	resids[28] =  + 1 * ydots[28] - dEqs[28];
	resids[29] =  + 1 * ydots[29] - dEqs[29];
	resids[30] =  + 1 * ydots[30] - dEqs[30];
	resids[31] =  + 1 * ydots[31] - dEqs[31];
	resids[32] =  + 1 * ydots[32] - dEqs[32];
	resids[33] =  - dEqs[33];
	resids[34] =  - dEqs[34];
	resids[35] =  - dEqs[35];
	resids[36] =  - dEqs[36];
	resids[37] =  + 1 * ydots[37] - dEqs[37];
	resids[38] =  + 1 * ydots[38] - dEqs[38];
	resids[39] =  + 1 * ydots[39] - dEqs[39];
	resids[40] =  + 1 * ydots[40] - dEqs[40];
	resids[41] =  + 1 * ydots[41] - dEqs[41];
	resids[42] =  + 1 * ydots[42] - dEqs[42];
	resids[43] =  + 1 * ydots[43] - dEqs[43];
	resids[44] =  + 1 * ydots[44] - dEqs[44];
	resids[45] =  + 1 * ydots[45] - dEqs[45];
	resids[46] =  + 1 * ydots[46] - dEqs[46];
	resids[47] =  + 1 * ydots[47] - dEqs[47];
	resids[48] =  + 1 * ydots[48] - dEqs[48];
	resids[49] =  + 1 * ydots[49] - dEqs[49];
	resids[50] =  + 1 * ydots[50] - dEqs[50];
	resids[51] =  + 1 * ydots[51] - dEqs[51];
	resids[52] =  + 1 * ydots[52] - dEqs[52];
	resids[53] =  + 1 * ydots[53] - dEqs[53];
	resids[54] =  + 1 * ydots[54] - dEqs[54];
	resids[55] =  + 1 * ydots[55] - dEqs[55];
	resids[56] =  + 1 * ydots[56] - dEqs[56];
	resids[57] =  + 1 * ydots[57] - dEqs[57];
	resids[58] =  + 1 * ydots[58] - dEqs[58];
	resids[59] =  + 1 * ydots[59] - dEqs[59];
	resids[60] =  + 1 * ydots[60] - dEqs[60];
	resids[61] =  + 1 * ydots[61] - dEqs[61];
	resids[62] =  + 1 * ydots[62] - dEqs[62];
	resids[63] =  + 1 * ydots[63] - dEqs[63];
	resids[64] =  + 1 * ydots[64] - dEqs[64];
	resids[65] =  + 1 * ydots[65] - dEqs[65];
	resids[66] =  + 1 * ydots[66] - dEqs[66];
	resids[67] =  + 1 * ydots[67] - dEqs[67];
	resids[68] =  + 1 * ydots[68] - dEqs[68];
	resids[69] =  + 1 * ydots[69] - dEqs[69];
	resids[70] =  + 1 * ydots[70] - dEqs[70];
	resids[71] =  + 1 * ydots[71] - dEqs[71];
	resids[72] =  + 1 * ydots[72] - dEqs[72];
	resids[73] =  + 1 * ydots[73] - dEqs[73];
	resids[74] =  + 1 * ydots[74] - dEqs[74];
	resids[75] =  + 1 * ydots[75] - dEqs[75];

	#ifdef NON_NEGATIVE
		return 0;
	#else
		return 0;
	#endif

};

