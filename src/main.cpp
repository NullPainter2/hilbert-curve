//#include <windows.h>
#include <stdio.h>
#include <iostream>
//#include <string>
//#include <vector>
#include <assert.h>

#include "hilbert.h"

#define assert2(value, cond) \
        if(!(cond)) { \
            printf( "for %d: ", value ); \
            assert(cond); \
        }

#define assert3(value1, value2, cond) \
        if(!(cond)) { \
            printf( "\nfor (%d, %d): ", value1, value2 ); \
            assert(cond); \
        }

int h22( int x, int y )
{
    assert2(x,x>=0 && x <=1);
    assert2(y,y>=0 && y <=1);
    int mm[] = {0,3,1,2};
    return mm[ y * 2 + x ];
}

int h44( int x, int y )
{
    assert2(x,x>=0 && x <4);
    assert2(y,y>=0 && y <4);

    int isLeft = x < 2; 
    int isRight = !isLeft;
    int isTop = y < 2;
    int isBottom = !isTop;

    if( isTop && isLeft ) {
        return( 0 + h22(y,x));
    }
    if( isTop && isRight ) {
        int x2 = x - 2;
        return( 12 + h22(1-y,1-x2));
    }
    if( isBottom && isLeft ) {
        int y2 = y - 2;
        return( 4 + h22(x,y2));
    }
    if( isBottom && isRight ) {
        int x2 = x - 2;
        int y2 = y - 2;
        return( 8 + h22(x2,y2));
    }
    
    assert( "impossiburu! h44 should cover this case" == NULL  );

    return -1;
}

int h88( int x, int y )
{
    // maybe it is just 44 again ???

    assert2(x,x>=0 && x <8);
    assert2(y,y>=0 && y <8);

    int isLeft = x < 4; 
    int isRight = !isLeft;
    int isTop = y < 4;
    int isBottom = !isTop;

    if( isTop && isLeft ) {
        return( 0 + h44(y,x)); // checks without any problems with wiki picture!
    }
    if( isTop && isRight ) {
        int x2 = x - 4;
        return( 12*4 + h44(3-y,3-x2)); // it is 3 - !!!
    }
    if( isBottom && isLeft ) {
        int y2 = y - 4;
        return( 4*4 + h44(x,y2)); // only offset 16, otherwise checks
    }
    if( isBottom && isRight ) {
        
        int x2 = x - 4;
        int y2 = y - 4;
        return( 8*4 + h44(x2,y2)); // offset needst to be multiplied by 4, but checks
    }
    
    assert( "impossiburu! h88 should cover this case" == NULL  );

    return -1;
}

// First version which worked, keep it for regresion testing and move improved versions to hilbert()
int hnn( int x, int y, int n )
{
    if( n <= 2 )
    {
        return h22( x, y );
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
        return( 0 + hnn(y,x,(N/2)));
    }
    if( isTop && isRight ) {
        int x2 = x - (N/2);
        return( count/4*3 + hnn((N/2-1) - y, (N/2-1) - x2, (N/2)));
    }
    if( isBottom && isLeft ) {
        int y2 = y - (N/2);
        return( count/4 + hnn(x,y2,(N/2)));
    }
    if( isBottom && isRight ) {
        
        int x2 = x - (N/2);
        int y2 = y - (N/2);
        return( count/4*2 + hnn(x2,y2,(N/2)));
    }
    
    assert( "impossiburu! hnn should cover this case" == NULL  );

    return -1;    
}


int main( int argc, char **argv )
{

    //
    // TESTS:
    //
    
    assert(hilbert_is_power_of_2(1));
    assert(hilbert_is_power_of_2(2));
    assert(hilbert_is_power_of_2(64));
    assert(hilbert_is_power_of_2(256));
    assert(!hilbert_is_power_of_2(255));
    assert(!hilbert_is_power_of_2(-1));
    assert(!hilbert_is_power_of_2(137));
    assert(!hilbert_is_power_of_2(3));

    //
    // Hilbert
    //
    printf( "x,y: bottom row in 4x4 hilbert\n" );
    for(int y=0;y<2;y++)
    {
        for(int x=0;x<2;x++)
        {
            printf("%d ", h22(x,y));
        }
        printf("\n");
    }

    printf( "\ny,x: first one in 4x4 hilbert\n" );
    for(int y=0;y<2;y++)
    {
        for(int x=0;x<2;x++)
        {
            printf("%d ", h22(y,x));
        }
        printf("\n");
    }

    printf( "\n1-x,1-y: the right corner fits, so mabye just flip them ???\n" );
    for(int y=0;y<2;y++)
    {
        for(int x=0;x<2;x++)
        {
            printf("%d ", h22(1-x,1-y));
        }
        printf("\n");
    }

    printf( "\n1-y,1-x:\n" );
    for(int y=0;y<2;y++)
    {
        for(int x=0;x<2;x++)
        {
            printf("%d ", h22(1-y,1-x));
        }
        printf("\n");
    }
    
    printf( "\nLet's try hilbert for 4x4\n" );
    for(int y=0;y<4;y++)
    {
        for(int x=0;x<4;x++)
        {
            int isLeft = x < 2; 
            int isRight = !isLeft;
            int isTop = y < 2;
            int isBottom = !isTop;
            
            if( isTop && isLeft ) {
                printf("%d", 0 + h22(y,x));
            }
            if( isTop && isRight ) {
                int x2 = x - 2;
                printf("%d", 12 + h22(1-y,1-x2));
            }
            if( isBottom && isLeft ) {
                int y2 = y - 2;
                printf("%d", 4 + h22(x,y2));
            }
            if( isBottom && isRight ) {
                int x2 = x - 2;
                int y2 = y - 2;
                printf("%d", 8 + h22(x2,y2));
            }
            
            printf( " " );
        }
        printf( "\n" );
    }

    printf( "\nLet's pull it into function as we did before\n" );
    for(int y=0;y<4;y++)
    {
        for(int x=0;x<4;x++)
        {
            printf("%d ", h44(x,y));
        }
        printf("\n");
    }
   
    printf( "\nHilbert 8x8 ...\n" );
    for(int y=0;y<8;y++)
    {
        for(int x=0;x<8;x++)
        {
            printf("%d ", h88(x,y));
        }
        printf("\n");
    }

    printf( "\nHilbert 8x8 using recursion ...\n" );
    for(int y=0;y<8;y++)
    {
        for(int x=0;x<8;x++)
        {
            assert3(x,y,hnn(x,y,8) == hilbert(x,y,8));
            printf("%d ", hilbert(x,y,8));
        }
        printf("\n");
    }

    printf( "\nHilbert 4x4 using recursion ...\n" );
    for(int y=0;y<4;y++)
    {
        for(int x=0;x<4;x++)
        {
            assert3(x,y,hnn(x,y,4) == hilbert(x,y,4));
            printf("%d ", hilbert(x,y,4));
        }
        printf("\n");
    }
    
    
    return 0;
}