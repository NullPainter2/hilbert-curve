#pragma once

#include <assert.h>

// handy for debugging on command line
#define assert2(value, cond) \
        if(!(cond)) { \
            printf( "\nfor %d: ", value ); \
            assert(cond); \
        }
        
int hilbert22( int x, int y )
{
    assert2(x,x>=0 && x <=1);
    assert2(y,y>=0 && y <=1);
    int mm[] = {0,3,1,2};
    return mm[ y * 2 + x ];
}      

int hilbert( int x, int y, int n )
{
    if( n <= 2 )
    {
        return hilbert22( x, y );
    }

    int N = n;

    assert2(x,x>=0 && x <N);
    assert2(y,y>=0 && y <N);

    int isLeft = x < (N/2); 
    int isRight = !isLeft;
    int isTop = y < (N/2);
    int isBottom = !isTop;
    
    int count = n*n;

    if( isTop && isLeft ) {
        return( 0 + hilbert(y,x,(N/2)));
    }
    if( isTop && isRight ) {
        int x2 = x - (N/2);
        return( count/4*3 + hilbert((N/2-1) - y, (N/2-1) - x2, (N/2)));
    }
    if( isBottom && isLeft ) {
        int y2 = y - (N/2);
        return( count/4 + hilbert(x,y2,(N/2)));
    }
    if( isBottom && isRight ) {
        
        int x2 = x - (N/2);
        int y2 = y - (N/2);
        return( count/4*2 + hilbert(x2,y2,(N/2)));
    }
    
    assert( "impossiburu! hilbert() should cover this case" == NULL  );

    return -1;    
}