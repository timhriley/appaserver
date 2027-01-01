/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/src_predictive/exchange.c				*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software. Visit appaserver.org	*/
/* -------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "String.h"
#include "appaserver_error.h"
#include "appaserver.h"
#include "piece.h"
#include "column.h"
#include "float.h"
#include "journal_propagate.h"
#include "exchange.h"

EXCHANGE_JOURNAL *exchange_journal_extract( LIST *tag_list )
{
	int check_number = 0;
	char *date_posted;
	char *amount_string;
	char *name;
	char *memo = {0};
	char *description;

	if ( !tag_list )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"tag_list is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	list_rewind( tag_list );

	tag_list =
		/* ---------------- */
		/* Returns tag_list */
		/* ---------------- */
		exchange_tag_seek_list(
			EXCHANGE_CHECKNUM_TAG,
			(char *)0 /* stop_tag */,
			tag_list );

	if ( !list_past_end( tag_list ) )
	{
		char *check_number_string;

		list_next( tag_list );
		check_number_string = list_get( tag_list );
		check_number = atoi( check_number_string );

	}

	list_rewind( tag_list );

	tag_list =
		exchange_tag_seek_list(
			EXCHANGE_DTPOSTED_TAG,
			(char *)0 /* stop_tag */,
			tag_list );

	if ( list_past_end( tag_list ) ) return NULL;

	list_next( tag_list );
	date_posted = list_get( tag_list );

	list_rewind( tag_list );

	tag_list =
		exchange_tag_seek_list(
			EXCHANGE_TRNAMT_TAG,
			(char *)0 /* stop_tag */,
			tag_list );

	if ( list_past_end( tag_list ) ) return NULL;

	list_next( tag_list );
	amount_string = list_get( tag_list );

	list_rewind( tag_list );

	tag_list =
		exchange_tag_seek_list(
			EXCHANGE_NAME_TAG,
			(char *)0 /* stop_tag */,
			tag_list );

	if ( list_past_end( tag_list ) ) return NULL;

	list_next( tag_list );
	name = list_get( tag_list );

	list_rewind( tag_list );

	tag_list =
		exchange_tag_seek_list(
			EXCHANGE_MEMO_TAG,
			(char *)0 /* stop_tag */,
			tag_list );

	if ( !list_past_end( tag_list ) )
	{
		list_next( tag_list );
		memo = list_get( tag_list );
	}

	description =
		/* --------------------------- */
		/* Returns name or heap memory */
		/* --------------------------- */
		exchange_journal_description(
			name,
			memo );

	return
	/* -------------- */
	/* Safely returns */
	/* -------------- */
	exchange_journal_new(
		check_number,
		date_posted,
		amount_string,
		description,
		0.0 /* balance */ );
}

EXCHANGE_JOURNAL *exchange_journal_new(
		int check_number,
		char *date_posted,
		char *amount_string,
		char *description,
		double balance )
{
	EXCHANGE_JOURNAL *exchange_journal;

	if ( !date_posted
	||   !amount_string
	||   !description )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"parameter is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	exchange_journal = exchange_journal_calloc();
	exchange_journal->journal = journal_calloc();

	exchange_journal->check_number = check_number;
	exchange_journal->journal->balance = balance;
	exchange_journal->amount = atof( amount_string );

	exchange_journal->journal->transaction_date_time =
		/* --------------------------------------------- */
		/* Returns heap memory				 */
		/* Not used. Needed to fill attribute in JOURNAL */
		/* --------------------------------------------- */
		exchange_journal_transaction_date_time(
			date_posted );

	exchange_journal->journal->debit_amount =
		exchange_journal_debit_amount(
			amount_string );

	exchange_journal->journal->credit_amount =
		exchange_journal_credit_amount(
			amount_string );

	exchange_journal->description = description;

	return exchange_journal;
}

EXCHANGE_JOURNAL *exchange_journal_calloc( void )
{
	EXCHANGE_JOURNAL *exchange_journal;

	if ( ! ( exchange_journal = calloc( 1, sizeof ( EXCHANGE_JOURNAL ) ) ) )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"calloc() returned empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	return exchange_journal;
}

char *exchange_journal_transaction_date_time( char *date_posted )
{
	char year[ 5 ];
	char month[ 3 ];
	char day[ 3 ];
	char hour[ 3 ];
	char minute[ 3 ];
	char second[ 3 ];
	char transaction_date_time[ 128 ];

	if ( !date_posted )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"date_posted is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	if ( strlen( date_posted ) < 14 )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"date_posted is too short: %s.",
			date_posted );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	/* Sample input: 20250404120000[0:GMT]	*/
	/*               ^   ^ ^ ^ ^ ^		*/
	/* 		 |   | | | | |		*/
	/*               Y   M D H M S		*/
	/*               0123456789012		*/
	/* ------------------------------------	*/
	string_substr( year, date_posted, 0, 4 );
	string_substr( month, date_posted, 4, 2 );
	string_substr( day, date_posted, 6, 2 );
	string_substr( hour, date_posted, 8, 2 );
	string_substr( minute, date_posted, 10, 2 );
	string_substr( second, date_posted, 12, 2 );

	snprintf(
		transaction_date_time,
		sizeof( transaction_date_time ),
		"%s-%s-%s %s:%s:%s",
		year,
		month,
		day,
		hour,
		minute,
		second );

	return strdup( transaction_date_time );
}

double exchange_journal_debit_amount( char *amount_string )
{
	double amount =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		string_atof( amount_string );

	if ( float_virtually_same( amount, 0.0 ) )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"amount_string is zero: %s.",
			amount_string );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	if ( amount < 0.0 )
	{
		return 0.0;
	}
	else
	{
		return amount;
	}
}

double exchange_journal_credit_amount( char *amount_string )
{
	double amount =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		string_atof( amount_string );

	if ( float_virtually_same( amount, 0.0 ) )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"amount_string is zero: %s.",
			amount_string );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	if ( amount < 0.0 )
	{
		return -amount;
	}
	else
	{
		return 0.0;
	}
}

double exchange_journal_begin_amount(
		LIST *exchange_journal_list,
		double exchange_balance_amount )
{
	LIST *extract_list;
	JOURNAL *journal;

	extract_list =
		exchange_journal_extract_list(
			exchange_journal_list );

	if ( !list_length( extract_list ) )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"exchange_journal_extract_list() returned empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	journal_propagate_previous_balance_set(
		extract_list
			/* journal_list in/out */,
		exchange_balance_amount
			/* end_balance */ );

	journal_propagate_balance_set(
		extract_list
			/* journal_list in/out */,
		1 /* accumulate_debit */ );

	journal = list_first( extract_list );

	return journal->previous_balance;
}

LIST *exchange_journal_extract_list( LIST *exchange_journal_list )
{
	EXCHANGE_JOURNAL *exchange_journal;
	LIST *extract_list = list_new();

	if ( list_rewind( exchange_journal_list ) )
	do {
		exchange_journal = list_get( exchange_journal_list );

		list_set( extract_list, exchange_journal->journal );

	} while ( list_next( exchange_journal_list ) );

	if ( !list_length( extract_list ) )
	{
		list_free( extract_list );
		extract_list = NULL;
	}
	return extract_list;
}

EXCHANGE *exchange_fetch(
		char *application_name,
		char *exchange_format_filename,
		char *upload_directory )
{
	EXCHANGE *exchange;
	FILE *input_pipe;

	if ( !application_name
	||   !exchange_format_filename
	||   !upload_directory )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"parameter is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	exchange = exchange_calloc();

	exchange->exchange_format_filename = exchange_format_filename;

	exchange->filespecification =
		/* --------------------- */
		/* Returns static memory */
		/* --------------------- */
		exchange_filespecification(
			application_name,
			exchange_format_filename,
			upload_directory );

	exchange->system_string =
		/* ------------------- */
		/* Returns heap memory */
		/* ------------------- */
		exchange_system_string(
			exchange->filespecification );

	input_pipe =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		appaserver_input_pipe(
			exchange->system_string );

	exchange->file_list =
		exchange_file_list(
			input_pipe );

	pclose( input_pipe );

	/* list_display_stream( exchange->file_list, stderr ); */

	exchange->open_tag_boolean =
		exchange_open_tag_boolean(
			EXCHANGE_OFX_TAG,
			exchange->file_list );

	if ( !exchange->open_tag_boolean )
	{
		return exchange;
	}

	exchange->financial_institution =
		/* --------------------------- */
		/* Returns heap memory or null */
		/* --------------------------- */
		exchange_financial_institution(
			EXCHANGE_ORG_TAG,
			exchange->file_list );

	exchange->exchange_transaction_list =
		exchange_transaction_list(
			EXCHANGE_STMTTRN_TAG,
			EXCHANGE_STMTTRN_END_TAG,
			exchange->file_list /* in/out */ );

	exchange->exchange_journal_list =
		exchange_journal_list(
			exchange->exchange_transaction_list );

	if ( !list_length( exchange->exchange_journal_list ) )
		return exchange;

	list_rewind( exchange->file_list );

	exchange->balance_amount =
		exchange_balance_amount(
			EXCHANGE_BALAMT_TAG,
			exchange->file_list );

	exchange->exchange_journal_begin_amount =
		exchange_journal_begin_amount(
			exchange->exchange_journal_list
			/* Sets journal->previous_balance and balance */,
			exchange->balance_amount );

	exchange->minimum_date_string =
		/* ------------------- */
		/* Returns heap memory */
		/* ------------------- */
		exchange_minimum_date_string(
			list_first(
				exchange->
					exchange_journal_list )
					/* first_exchange_journal */ );

	return exchange;
}

EXCHANGE *exchange_calloc( void )
{
	EXCHANGE *exchange;

	if ( ! ( exchange = calloc( 1, sizeof ( EXCHANGE ) ) ) )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"calloc() returned empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	return exchange;
}

char *exchange_financial_institution(
		const char *exchange_org_tag,
		LIST *exchange_file_list )
{
	(void)list_rewind( exchange_file_list );

	exchange_file_list =
		/* ------------ */
		/* Returns list */
		/* ------------ */
		exchange_tag_seek_list(
			exchange_org_tag,
			(char *)0 /* stop_tag */,
			exchange_file_list );

	if ( list_past_end( exchange_file_list ) ) return NULL;

	list_next( exchange_file_list );

	return list_get( exchange_file_list );
}

double exchange_balance_amount(
		const char *exchange_balamt_tag,
		LIST *exchange_file_list )
{
	(void)list_rewind( exchange_file_list );

	exchange_file_list =
		/* -------------------------- */
		/* Returns exchange_file_list */
		/* -------------------------- */
		exchange_tag_seek_list(
			exchange_balamt_tag,
			(char *)0 /* stop_tag */,
			exchange_file_list );

	if ( list_past_end( exchange_file_list ) )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"exchange_tag_seek_list(%s) returned empty.",
			exchange_balamt_tag );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	list_next( exchange_file_list );

	return
	string_atof(
		(char *)list_get(
			exchange_file_list ) );
}

LIST *exchange_tag_seek_list(
		const char *tag,
		char *stop_tag,
		LIST *exchange_file_list )
{
	char *get;

	while ( !list_past_end( exchange_file_list ) )
	{
		get = list_get( exchange_file_list );

		if ( stop_tag )
		{
			if ( exchange_tag_boolean(
				(const char *)stop_tag,
				get ) )
			{
				return exchange_file_list;
			}
		}

		if ( exchange_tag_boolean( tag, get ) )
		{
			return exchange_file_list;
		}

		list_next( exchange_file_list );
	}

	return exchange_file_list;
}

int exchange_journal_compare_function(
		EXCHANGE_JOURNAL *exchange_journal_from_list,
		EXCHANGE_JOURNAL *exchange_journal_compare )
{
	JOURNAL *journal_from_list = exchange_journal_from_list->journal;
	JOURNAL *journal_compare = exchange_journal_compare->journal;

	return
	string_strcmp(
		journal_from_list->transaction_date_time,
		journal_compare->transaction_date_time );
}

boolean exchange_open_tag_boolean(
		const char *exchange_ofx_tag,
		LIST *exchange_file_list )
{
	(void)list_rewind( exchange_file_list );

	exchange_file_list =
		/* -------------------------- */
		/* Returns exchange_file_list */
		/* -------------------------- */
		exchange_tag_seek_list(
			exchange_ofx_tag,
			(char *)0 /* stop_tag */,
			exchange_file_list );

	return !list_past_end( exchange_file_list );
}

boolean exchange_tag_boolean(
		const char *tag,
		char *list_get )
{
	if ( !list_get )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"list_get is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	if ( string_strcmp( (char *)tag, list_get ) == 0 )
		return 1;
	else
		return 0;
}

char *exchange_journal_description(
		char *name,
		char *memo )
{
	char description[ 1024 ];

	if ( !name )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"name is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	(void)string_search_replace(
		name /* source_destination */,
		"&amp;" /* search_string */,
		"&" /* replace_string */ );

	(void)string_trim_character(
		name /* source_destination */,
		'\\' );

	if ( !memo ) return name;

	if ( strcmp(
		name,
		memo ) == 0 )
	{
		return name;
	}

	if ( isdigit( *memo )
	||   *memo == '-' )
	{
		snprintf(
			description,
			sizeof ( description ),
			"%s%s",
			name,
			memo );
	}
	else
	{
		snprintf(
			description,
			sizeof ( description ),
			"%s %s",
			name,
			memo );
	}

	return strdup( description );
}

char *exchange_minimum_date_string( EXCHANGE_JOURNAL *first_exchange_journal )
{
	char *transaction_date_time;
	char minimum_date_string[ 128 ];

	if ( !first_exchange_journal
	||   !first_exchange_journal->journal )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"first_exchange_journal is empty or incomplete." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	transaction_date_time =
		first_exchange_journal->
			journal->
			transaction_date_time;

	(void)column( minimum_date_string, 0, transaction_date_time );

	return strdup( minimum_date_string );
}

char *exchange_filespecification(
		char *application_name,
		char *exchange_format_filename,
		char *upload_directory )
{
	static char filespecification[ 128 ];

	if ( !application_name
	||   !exchange_format_filename
	||   !upload_directory )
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
		filespecification,
		sizeof ( filespecification ),
		"%s/%s/%s",
		upload_directory,
		application_name,
		exchange_format_filename );

	return filespecification;
}

LIST *exchange_journal_list( LIST *exchange_transaction_list )
{
	LIST *list = list_new();
	EXCHANGE_TRANSACTION *exchange_transaction;
	EXCHANGE_JOURNAL *exchange_journal;

	if ( list_rewind( exchange_transaction_list ) )
	do {
		exchange_transaction = list_get( exchange_transaction_list );

		exchange_journal =
			exchange_journal_extract(
				exchange_transaction->tag_list );

		if ( exchange_journal )
		{
			list_set_order(
				list,
				exchange_journal,
				exchange_journal_compare_function );
		}

	} while ( list_next( exchange_transaction_list ) );

	if ( !list_length( list ) )
	{
		list_free( list );
		list = NULL;
	}

	return list;
}

LIST *exchange_file_list( FILE *appaserver_input_pipe )
{
	return
	list_stream_fetch(
		appaserver_input_pipe );
}

char *exchange_system_string( char *exchange_filespecification )
{
	char system_string[ 1024 ];

	if ( !exchange_filespecification )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"exchange_filespecification is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	snprintf(
		system_string,
		sizeof ( system_string ),
		"cat %s | "
		"xml_separate.e | "
		"sed_remove_leading_spaces.sh",
		exchange_filespecification );

	return strdup( system_string );
}

void exchange_journal_list_raw_display( LIST *exchange_journal_list )
{
	EXCHANGE_JOURNAL *exchange_journal;
	char *raw_display;


	if ( list_rewind( exchange_journal_list ) )
	do {
		exchange_journal = list_get( exchange_journal_list );

		/* Returns heap memory */
		/* ------------------- */
		raw_display = exchange_journal_raw_display( exchange_journal );

		fprintf( stderr, "%s\n\n", raw_display );

		free( raw_display );

	} while ( list_next( exchange_journal_list ) );
}

char *exchange_journal_raw_display( EXCHANGE_JOURNAL *exchange_journal )
{
	char raw_display[ 1024 ];
	char *ptr = raw_display;

	if ( !exchange_journal
	||   !exchange_journal->journal )
	{
		fprintf(stderr,
	"ERROR in %s/%s()/%d: exchange_journal is empty or incomplete.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	ptr += sprintf(
		ptr,
		"transaction_date_time=%s;",
		exchange_journal->journal->transaction_date_time );

	ptr += sprintf(
		ptr,
		"description=%s;",
		exchange_journal->description );

	ptr += sprintf(
		ptr,
		"previous_balance=%.2lf;",
		exchange_journal->journal->previous_balance );

	ptr += sprintf(
		ptr,
		"debit_amount=%.2lf;",
		exchange_journal->journal->debit_amount );

	ptr += sprintf(
		ptr,
		"credit_amount=%.2lf;",
		exchange_journal->journal->credit_amount );

	ptr += sprintf(
		ptr,
		"balance=%.2lf;",
		exchange_journal->journal->balance );

	return strdup( raw_display );
}

LIST *exchange_transaction_list(
		const char *exchange_stmttrn_tag,
		const char *exchange_stmttrn_end_tag,
		LIST *exchange_file_list /* in/out */ )
{
	LIST *transaction_list = list_new();
	EXCHANGE_TRANSACTION *exchange_transaction;

	list_rewind( exchange_file_list );

	while ( 1 )
	{
		exchange_transaction =
			exchange_transaction_new(
				exchange_stmttrn_tag,
				exchange_stmttrn_end_tag,
				exchange_file_list );

		if ( !exchange_transaction ) break;

		list_set( transaction_list, exchange_transaction );
	}

	if ( !list_length( transaction_list ) )
	{
		list_free( transaction_list );
		transaction_list = NULL;
	}

	return transaction_list;
}

EXCHANGE_TRANSACTION *exchange_transaction_new(
	const char *exchange_stmttrn_tag,
	const char *exchange_stmttrn_end_tag,
	LIST *exchange_file_list )
{
	EXCHANGE_TRANSACTION *exchange_transaction;
	char *get;

	exchange_transaction = exchange_transaction_calloc();
	exchange_transaction->tag_list = list_new();

	while ( 1 )
	{
		exchange_file_list =
			exchange_tag_seek_list(
				exchange_stmttrn_tag,
				(char *)0 /* stop_tag */,
				exchange_file_list );

		if ( list_past_end( exchange_file_list ) ) return NULL;

		list_next( exchange_file_list );

		while ( 1 )
		{
			get = list_get( exchange_file_list );

			if ( string_loose_strcmp(
				(char *)exchange_stmttrn_end_tag,
				get ) == 0 )
			{
				return exchange_transaction;
			}

			list_set(
				exchange_transaction->tag_list,
				get );

			list_next( exchange_file_list );

			/* If no closing tag */
			/* ----------------- */
			if ( list_past_end( exchange_file_list ) )
			{
				return exchange_transaction;
			}
		}
	}

	return exchange_transaction;
}

EXCHANGE_TRANSACTION *exchange_transaction_calloc( void )
{
	EXCHANGE_TRANSACTION *exchange_transaction;

	if ( ! ( exchange_transaction =
			calloc( 1,
				sizeof ( EXCHANGE_TRANSACTION ) ) ) )
	{
		char message[ 1024 ];

		snprintf(
			message,
			sizeof ( message ),
			"calloc() returned empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	return exchange_transaction;
}

