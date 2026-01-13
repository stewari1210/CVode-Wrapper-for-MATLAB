#include "../dxdt.h"



int rhs( realtype t, N_Vector y, N_Vector ydot, void *f_data ) {

	struct mData *data = ( struct mData * ) f_data;

	realtype dx , p1 , p2 , p3 , u1 , x1 , x2 ;

	realtype *stateVars;
	realtype *ydots;

	stateVars = NV_DATA_S(y);
	ydots = NV_DATA_S(ydot);

	p1 =data->p[0];
	p2 =data->p[1];
	p3 =data->p[2];
	x1 =stateVars[0];
	x2 =stateVars[1];
	u1 =data->u[0];
	
	ydots[0] =u1 -p1 *x1 +p2 *x2;
	ydots[1] =p1 *x1 - ((p3/5.0)+p2) *x2;
	


	#ifdef NON_NEGATIVE
		return 0;
	#else
		return 0;
	#endif

};

