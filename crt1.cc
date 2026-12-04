// func. prototypes 
void main (void);

extern char bss_end, bss_beg;

typedef void ( *FPV )( );

extern FPV ctor_beg[ ];
extern FPV ctor_end[ ];

int crt1 ( void )
{   
    // initialize .bss section
    char * bssP;
    bssP = &bss_beg;
    for (int i = 0 ; i < (bss_end - bss_beg) ; i++)
    {
	*bssP++ = 0;
    }

// call static ctors, enable interrupts
   for ( int i = 0; i < ( ctor_end - ctor_beg ); i++ )
   {
	( *ctor_beg[ i ] )( );
   }
	asm( "cli" );

// call main(), of course
    main ();
// disable interrupts, call static dtors
	asm( "sei" );
// do something, blink LED if possible
    while (true)
    {
	;
    }
}


