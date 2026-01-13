%% Declare State Vars, Pars, Cons etc
clear; clear mymodel2C; 
% Path to your parser directory
addpath('C:\Users\Shivendra\Documents\MATLAB\Parser')
% addpath('C:\Users\shive_000\Documents\MATLAB\Parser')

% Number of state variables
mStruct.s.x1 = 1;
mStruct.s.x2 = 2;

% Number of parameters
mStruct.p.k1 = 1;
mStruct.p.k2 = 2;
mStruct.p.k3 = 3;

% Number of inputs
mStruct.u.u1 = 1;

% Number of constants
mStruct.c.c1 = 1;

%% Convert M-file to C and compile MEX file
odeInput = 'mymodel2.m';
options = cParserSet( 'blockSize', 5000 );
convertToC( mStruct, odeInput, {}, options );
compileC( 'mymodel2C' );