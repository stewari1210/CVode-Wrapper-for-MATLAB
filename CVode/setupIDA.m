% This file compiles IDA for use with MATLAB
chooseCompiler;
mkdir( [cvodeDir '/tmp'] );

% List of directories to include in the compilation
list = { 'ida' 'nvec_ser' 'sundials' };

% Make a list of filenames to include in the compilation
names       = '';
if ispc
    sourceDir   = [ parserDir 'CVode\' ];
else
    sourceDir   = [ parserDir 'CVode/' ];
end

for q = 1 : length( list )
    fList = dir( sprintf( '%s/ida_src/src/%s/*.c', sourceDir, list{q} ) );
    
    for l = 1 : length( fList )
        names = sprintf( '%s ''%s/ida_src/src/%s/%s''', names, sourceDir, list{q}, fList(l).name );
    end
end

for q = 1 : length( list )
    tmp = ls( sprintf( '%s/ida_src/src/%s/*.c', sourceDir, list{q}  ) );
    % Under Windows we need to add the directory name
    % under linux this is already done.
    if ~isunix
        tmp = [ repmat( sprintf( '%s/ida_src/src/%s/', sourceDir, list{q} ), size( tmp, 1 ), 1 ), tmp, repmat( ' ', size( tmp, 1 ), 1 )];
    end
    
    [a, b] = size(tmp);
    
    names = [ names '  ' reshape( tmp.', 1, a*b ) ];
end

% Get rid of extra spaces since the compiler seems to dislike these.
nLen = 1;
len = length( names );
while( nLen < len )
    len = nLen;
    names = strrep( names, sprintf( '\n' ), ' ' );
    names = strrep( names, sprintf( '\r\n' ), ' ' );
    names = strrep( names, '  ', ' ' );
    nLen = length( names );
end

if ( compiler < 3 )
    % Compile the CVode source files!
%     eval( sprintf( 'mex -v -c -O -outdir tmp -I"ida_src/include/ %s COMPFLAGS="$COMPFLAGS %s"', cvodeDir,sourceDir,names, flags ) );
    eval( sprintf( 'mex -largeArrayDims -v -c -O -outdir ''%s/tmp'' -I''%s/ida_src/include/'' %s COMPFLAGS="$COMPFLAGS %s"', cvodeDir, sourceDir, names, flags ) );

end

% Bind the object code files into a library.
% To be able to do that the lib.exe needs to be 
% in the system path.
disp('Generating library ...');

% MSVC
if compiler == 2
    disp( 'Compiler: Microsoft Visual C++' )

    curDir = pwd;
%     cd( [ compilerLocation '\bin\'] )
    
    p = [ sprintf( 'PATH=%s\\Common7\\IDE;%s\\VC\\BIN;%s\\Common7\\Tools;%s\\Framework\\v3.5;%s\\Framework\\v2.0.50727;%s\\VC\\VCPackages\nlib "%s\\tmp\\*.obj" /OUT:"%s\\lib\\%s"\ncd\n', vsroot, vsroot, vsroot, netroot, netroot, vsroot, curDir, curDir, idaName ) ];
    
%     fid = fopen( [ compilerLocation '\bin\mslibmaker.bat' ], 'w' );
%         fprintf( fid, '%s\n', p );
%     fclose( fid );  
    fid = fopen( [ 'mslibmaker.bat' ], 'w' );
        fprintf( fid, '%s\n', p );
    fclose( fid );  
    
    dos( 'mslibmaker', '-echo' );
    delete mslibmaker.bat;
    
    cd( curDir );
    delete( [ cvodeDir '/tmp/*.obj' ] );
    rmdir( [ cvodeDir '/tmp' ] )
end

% GCC win
if compiler == 3
    eval( sprintf( 'mex %s -v -c -outdir ''%s/tmp'' -I ''%s/ida_src/include/'' ''%s'' COMPFLAGS="$COMPFLAGS %s" "%s" "%s"', extraflags, cvodeDir, sourceDir, names, flags, lapack, blas ) );

    clear names, tmp;
    names = '';
    tmp = ls( sprintf( '%s\\tmp\\*.obj', cvodeDir ) );
    
    tmp = [ repmat( sprintf( '"%s\\tmp\\', cvodeDir ), size( tmp, 1 ), 1 ), tmp, repmat( '" ', size( tmp, 1 ), 1 )];
    [a, b] = size(tmp);
    names = [ names reshape( tmp.', 1, a*b ) ];

    nLen = 1;
    len = length( names );
    while( nLen < len )
        len = nLen;
        names = strrep( names, '  ', ' ' );
        nLen = length( names );
    end
    
    if ( exist( sprintf( '%s\\lib\\%s', cvodeDir, idaName ) ) ~= 0 )
        delete( sprintf( '%s\\lib\\%s', cvodeDir, idaName ) );
        disp( 'Old library deleted and updated with new version' );
    end
    
    eval( ['!' cygwinLib 'ar cr ' sprintf( '"%s\\lib\\%s" %s', cvodeDir, idaName, names ) ] );
    
    delete( [ cvodeDir '/tmp/*.obj' ] );
    rmdir( [ cvodeDir '/tmp' ] )

end

% GCC linux
if compiler == 4
    eval( strrep( strcat( sprintf( 'mex %s -v -c -outdir ''%s/tmp'' -I''%s/ida_src/include/'' %s CFLAGS="$CFLAGS -fPIC %s"', extraflags, cvodeDir, sourceDir, names, flags ) ), sprintf( '\n' ), ' ' ) );

    clear names;
    names = '';
    tmp = ls( sprintf( '%s/tmp/*.o', cvodeDir ) );
    
    tmp = strrep( tmp, sprintf('\n'), ' ' );
    names = strrep( tmp, sprintf('\t'), ' ' );  

    if ( exist( sprintf( '%s/lib/%s', cvodeDir, idaName ) ) ~= 0 )
        delete( sprintf( '%s/lib/%s', cvodeDir, idaName ) );
        disp( 'Old library deleted and updated with new version' );
    end
    ['ar cr ' sprintf( '"%s/lib/%s" %s', cvodeDir, idaName, strrep( names, '''', '"' ) ) ]
    system( ['ar cr ' sprintf( '"%s/lib/%s" %s', cvodeDir, idaName, strrep( names, '''', '"' ) ) ] );
    
    delete( [ cvodeDir '/tmp/*.o' ] );
    rmdir( [ cvodeDir '/tmp' ] )

end

% Clang/GCC macOS
if compiler == 5
    disp( 'Compiler: Clang/GCC on macOS' );
    
    % Compile with macOS-specific flags
    eval( strrep( strcat( sprintf( 'mex %s -v -c -outdir ''%s/tmp'' -I''%s/ida_src/include/'' %s CFLAGS="$CFLAGS -fPIC %s"', extraflags, cvodeDir, sourceDir, names, flags ) ), sprintf( '\n' ), ' ' ) );

    clear names;
    names = '';
    tmp = ls( sprintf( '%s/tmp/*.o', cvodeDir ) );
    
    tmp = strrep( tmp, sprintf('\n'), ' ' );
    names = strrep( tmp, sprintf('\t'), ' ' );  

    if ( exist( sprintf( '%s/lib/%s', cvodeDir, idaName ) ) ~= 0 )
        delete( sprintf( '%s/lib/%s', cvodeDir, idaName ) );
        disp( 'Old library deleted and updated with new version' );
    end
    
    % Create static library using ar
    disp( ['Creating library: ' idaName] );
    archiveCmd = ['ar cr ' sprintf( '"%s/lib/%s" %s', cvodeDir, idaName, strrep( names, '''', '"' ) ) ];
    disp( archiveCmd );
    system( archiveCmd );
    
    % Run ranlib to create/update the archive index (recommended on macOS)
    ranlibCmd = ['ranlib ' sprintf( '"%s/lib/%s"', cvodeDir, idaName ) ];
    system( ranlibCmd );
    disp( 'Library indexed with ranlib' );
    
    delete( [ cvodeDir '/tmp/*.o' ] );
    rmdir( [ cvodeDir '/tmp' ] )

end

