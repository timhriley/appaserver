/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/src_predictive/feeder_row_exist.c			*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software. Visit appaserver.org	*/
/* -------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include "String.h"
#include "piece.h"
#include "sql.h"
#include "appaserver.h"
#include "appaserver_error.h"
#include "feeder_row.h"
#include "feeder_row_exist.h"

char *feeder_row_exist_where(
		char *feeder_account_name,
		char *feeder_match_minimum_date )
{
	static char where[ 128 ];

	if ( !feeder_account_name
	||   strcmp( feeder_account_name, "feeder_account" ) == 0
	||   !feeder_match_minimum_date )
	{
		char message[ 128 ];

		sprintf(message, "parameter is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	snprintf(
		where,
		sizeof ( where ),
		"feeder_account = '%s' and "
		"feeder_date >= '%s'",
		feeder_account_name,
		feeder_match_minimum_date );

	return where;
}

FEEDER_ROW_EXIST *feeder_row_exist_parse( char *input )
{
	FEEDER_ROW_EXIST *feeder_row_exist;
	char buffer[ 256 ];

	if ( !input || !*input ) return NULL;

	feeder_row_exist = feeder_row_exist_calloc();

	/* See FEEDER_ROW_EXIST_SELECT */
	/* --------------------------- */
	piece( buffer, SQL_DELIMITER, input, 0 );
	feeder_row_exist->feeder_date = strdup( buffer );

	piece( buffer, SQL_DELIMITER, input, 1 );
	feeder_row_exist->file_row_description = strdup( buffer );

	piece( buffer, SQL_DELIMITER, input, 2 );
	feeder_row_exist->transaction_date_time = strdup( buffer );

	piece( buffer, SQL_DELIMITER, input, 3 );
	feeder_row_exist->file_row_amount = atof( buffer );

	piece( buffer, SQL_DELIMITER, input, 4 );
	feeder_row_exist->file_row_balance = atof( buffer );

	return feeder_row_exist;
}

FEEDER_ROW_EXIST *feeder_row_exist_calloc( void )
{
	FEEDER_ROW_EXIST *feeder_row_exist;

	if ( ! ( feeder_row_exist = calloc( 1, sizeof ( FEEDER_ROW_EXIST ) ) ) )
	{
		char message[ 128 ];

		sprintf(message, "calloc() returned empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	return feeder_row_exist;
}

FEEDER_ROW_EXIST *feeder_row_exist_seek(
		char *international_date,
		char *description_embedded,
		LIST *feeder_row_exist_list )
{
	FEEDER_ROW_EXIST *feeder_row_exist;

	if ( !international_date
	||   !description_embedded )
	{
		char message[ 128 ];

		sprintf(message, "parameter is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	if ( list_rewind( feeder_row_exist_list ) )
	do {
		feeder_row_exist =
			list_get(
				feeder_row_exist_list );

		if ( strcmp(	feeder_row_exist->feeder_date,
				international_date ) == 0
		&&   strcmp(	feeder_row_exist->file_row_description,
				description_embedded ) == 0 )
		{
			return feeder_row_exist;
		}

	} while ( list_next( feeder_row_exist_list ) );

	return NULL;
}

LIST *feeder_row_exist_list(
		const char *feeder_row_table,
		char *feeder_account_name,
		char *feeder_match_minimum_date )
{
	LIST *list;
	char *tmp;
	FILE *input_pipe;
	char input[ 1024 ];

	if ( !feeder_account_name
	||   !feeder_match_minimum_date )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: parameter is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	list = list_new();

	input_pipe =
		appaserver_input_pipe(
			/* ------------------- */
			/* Returns heap memory */
			/* ------------------- */
			( tmp = feeder_row_exist_system_string(
				FEEDER_ROW_EXIST_SELECT,
				feeder_row_table,
				/* -------------------------- */
				/* Returns static[128] memory */
				/* -------------------------- */
				feeder_row_exist_where(
					feeder_account_name,
					feeder_match_minimum_date ) ) ) );

	while ( string_input( input, input_pipe, sizeof ( input ) ) )
	{
		list_set(
			list,
			feeder_row_exist_parse(
				input ) );
	}

	pclose( input_pipe );

	return list;
}

char *feeder_row_exist_system_string(
		const char *select,
		const char *table,
		char *where )
{
	char system_string[ 1024 ];

	if ( !where )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: where is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	snprintf(
		system_string,
		sizeof ( system_string ),
		"select.sh \"%s\" %s \"%s\" feeder_date",
		select,
		table,
		where );

	return strdup( system_string );
}

double feeder_row_exist_sum( LIST *feeder_row_list )
{
	FEEDER_ROW *feeder_row;
	double sum = 0.0;

	if ( list_rewind( feeder_row_list ) )
	do {
		feeder_row = list_get( feeder_row_list );

		if ( feeder_row->feeder_match->feeder_row_exist_seek )
		{
			sum +=
				feeder_row->
					feeder_match->
					feeder_row_exist_seek->
					file_row_amount;
		}

	} while ( list_next( feeder_row_list ) );

	return sum;
}

