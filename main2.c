/* Processed by ecpg (14.17 (Homebrew)) */
/* These include files are added by the preprocessor */
#include <ecpglib.h>
#include <ecpgerrno.h>
#include <sqlca.h>
/* End of automatic include section */

#line 1 "main2.pgc"
#include <iostream>
#include <ecpglib.h>
#include <ecpgerrno.h>
#include <sqlca.h>


#line 1 "/opt/homebrew/include/postgresql@14/sqlca.h"
#ifndef POSTGRES_SQLCA_H
#define POSTGRES_SQLCA_H

#ifndef PGDLLIMPORT
#if  defined(WIN32) || defined(__CYGWIN__)
#define PGDLLIMPORT __declspec (dllimport)
#else
#define PGDLLIMPORT
#endif							/* __CYGWIN__ */
#endif							/* PGDLLIMPORT */

#define SQLERRMC_LEN	150

#ifdef __cplusplus
extern "C"
{
#endif

struct sqlca_t
{
	char		sqlcaid[8];
	long		sqlabc;
	long		sqlcode;
	struct
	{
		int			sqlerrml;
		char		sqlerrmc[SQLERRMC_LEN];
	}			sqlerrm;
	char		sqlerrp[8];
	long		sqlerrd[6];
	/* Element 0: empty						*/
	/* 1: OID of processed tuple if applicable			*/
	/* 2: number of rows processed				*/
	/* after an INSERT, UPDATE or				*/
	/* DELETE statement					*/
	/* 3: empty						*/
	/* 4: empty						*/
	/* 5: empty						*/
	char		sqlwarn[8];
	/* Element 0: set to 'W' if at least one other is 'W'	*/
	/* 1: if 'W' at least one character string		*/
	/* value was truncated when it was			*/
	/* stored into a host variable.             */

	/*
	 * 2: if 'W' a (hopefully) non-fatal notice occurred
	 */	/* 3: empty */
	/* 4: empty						*/
	/* 5: empty						*/
	/* 6: empty						*/
	/* 7: empty						*/

	char		sqlstate[5];
};

struct sqlca_t *ECPGget_sqlca(void);

#ifndef POSTGRES_ECPG_INTERNAL
#define sqlca (*ECPGget_sqlca())
#endif

#ifdef __cplusplus
}
#endif

#endif

#line 6 "main2.pgc"


int main() {
    { ECPGconnect(__LINE__, 0, NULL, NULL, NULL, "DEFAULT", 0); }
#line 9 "main2.pgc"


    if (sqlca.sqlcode < 0) {
        std::cerr << "Connection failed: " << sqlca.sqlerrm.sqlerrmc << std::endl;
        return 1;
    }

    std::cout << "Connected to PostgreSQL successfully!" << std::endl;

    // Declare a cursor for fetching data
    /* declare my_cursor cursor for select id , first_name from mock_data */
#line 19 "main2.pgc"


    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "declare my_cursor cursor for select id , first_name from mock_data", ECPGt_EOIT, ECPGt_EORT);}
#line 21 "main2.pgc"

    if (sqlca.sqlcode < 0) {
        std::cerr << "Error opening cursor: " << sqlca.sqlerrm.sqlerrmc << std::endl;
        return 1;
    }

    // Declare host variables
    /* exec sql begin declare section */
         
         
    
#line 29 "main2.pgc"
 int id ;
 
#line 30 "main2.pgc"
 char name [ 100 ] ;
/* exec sql end declare section */
#line 31 "main2.pgc"


    while (true) {
        { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "fetch my_cursor", ECPGt_EOIT, 
	ECPGt_int,&(id),(long)1,(long)1,sizeof(int), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char,(name),(long)100,(long)1,(100)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EORT);}
#line 34 "main2.pgc"


        if (sqlca.sqlcode == 100) break; // End of result set
        if (sqlca.sqlcode < 0) {
            std::cerr << "Error fetching data: " << sqlca.sqlerrm.sqlerrmc << std::endl;
            break;
        }

        std::cout << "ID: " << id << ", Name: " << name << std::endl;
    }

    { ECPGdo(__LINE__, 0, 1, NULL, 0, ECPGst_normal, "close my_cursor", ECPGt_EOIT, ECPGt_EORT);}
#line 45 "main2.pgc"

    if (sqlca.sqlcode < 0) {
        std::cerr << "Error closing cursor: " << sqlca.sqlerrm.sqlerrmc << std::endl;
    }

    { ECPGdisconnect(__LINE__, "ALL");}
#line 50 "main2.pgc"

    std::cout << "Done fetching data." << std::endl;
    return 0;
}
