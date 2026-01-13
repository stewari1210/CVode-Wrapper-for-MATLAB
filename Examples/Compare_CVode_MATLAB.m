%% Solve using MATLAB
options_ode = odeset( 'RelTol', 1e-6, 'AbsTol', 1e-8 );
[t, y_MATLAB] = ode15s( @mymodel2, [0:.1:5], [3,5], options_ode, [2, 3, 4], [1] );
%% Solve using CVode MEX file
[t, y_odeC] = mymodel2C( [0:0.1:5], [3,5], [2, 3, 4], [1], [ 1e-6 1e-8 10 ] );
plot( t, y_MATLAB,t,y_odeC,'o');