/* --------------------------------------------------------------------	*/
/* $APPASERVER_HOME/src_appaserver/post_recall.c			*/
/* --------------------------------------------------------------------	*/
/* No warranty and freely available software. Visit appaserver.org	*/
/* --------------------------------------------------------------------	*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "piece.h"
#include "document.h"
#include "appaserver_error.h"
#include "post_recall.h"

int main( int argc, char **argv )
{
	char *unescape;
	char buffer[ 1024 ];
	char *application_name;
	char *session_key;
	char *login_name;
	char *role_name;
	char *folder_name;
	char *column_name;
	char *primary_data;
	POST_RECALL *post_recall;

	if ( argc < 1 )
	{
		fprintf(stderr,
	"Usage: %s application&session&login&role&folder&column&primary_data\n",
			argv[ 0 ] );
		exit ( 1 );
	}

	unescape =
		/* ------------------- */
		/* Returns heap memory */
		/* ------------------- */
		security_sql_injection_unescape(
			SECURITY_ESCAPE_CHARACTER_STRING,
			argv[ 1 ] /* datum */ );

	piece( buffer, '&', unescape, 0 );
	application_name = strdup( buffer );

	piece( buffer, '&', unescape, 1 );
	session_key = strdup( buffer );

	piece( buffer, '&', unescape, 2 );
	login_name = strdup( buffer );

	piece( buffer, '&', unescape, 3 );
	role_name = strdup( buffer );

	piece( buffer, '&', unescape, 4 );
	folder_name = strdup( buffer );

	piece( buffer, '&', unescape, 5 );
	column_name = strdup( buffer );

	piece( buffer, '&', unescape, 6 );
	primary_data = strdup( buffer );

	document_content_type_output();

	post_recall =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		post_recall_new(
			application_name,
			session_key,
			login_name,
			role_name,
			folder_name,
			column_name,
			primary_data );

	printf( "%s\n", post_recall->return_string );

	return 0;
}

