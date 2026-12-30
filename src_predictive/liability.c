/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/src_predictive/liability.c				*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software. Visit appaserver.org	*/
/* -------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "String.h"
#include "piece.h"
#include "date.h"
#include "sql.h"
#include "appaserver.h"
#include "folder.h"
#include "float.h"
#include "appaserver_error.h"
#include "entity.h"
#include "transaction.h"
#include "subclassification.h"
#include "application.h"
#include "account.h"
#include "journal.h"
#include "predictive.h"
#include "receivable.h"
#include "liability.h"

LIABILITY *liability_entity_fetch(
		char *full_name,
		char *contact_key,
		boolean fund_boolean,
		boolean contact_key_boolean,
		LIST *account_current_liability_name_list )
{
	LIABILITY *liability;

	if ( !full_name
	||   !list_length( account_current_liability_name_list ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: parameter is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	liability = liability_calloc();

	liability->string_in_clause =
		/* ------------------- */
		/* Returns heap memory */
		/* ------------------- */
		string_in_clause(
			account_current_liability_name_list );

	liability->entity_where =
		/* -------------------------- */
		/* Returns static[512] memory */
		/* -------------------------- */
		liability_entity_where(
			full_name,
			contact_key,
			liability->string_in_clause,
			contact_key_boolean );

	liability->journal_system_list =
		journal_system_list(
			/* ------------------- */
			/* Returns heap memory */
			/* ------------------- */
			journal_system_string(
				JOURNAL_SELECT,
				JOURNAL_TABLE,
				PREDICTIVE_FUND_COLUMN,
				ENTITY_CONTACT_KEY_COLUMN,
				fund_boolean,
				contact_key_boolean,
				liability->entity_where ),
			fund_boolean,
			contact_key_boolean,
			0 /* not fetch_account */,
			0 /* not fetch_subclassification */,
			0 /* not fetch_element */,
			0 /* not fetch_transaction */ );

	if ( !list_length( liability->journal_system_list ) )
	{
		free( liability );
		return NULL;
	}

	liability->journal_credit_debit_difference_sum =
		journal_credit_debit_difference_sum(
			liability->journal_system_list );

	if (	!liability->journal_credit_debit_difference_sum
	||	liability->journal_credit_debit_difference_sum < 0.0 )
	{
		list_free( liability->journal_system_list );
		free( liability );
		return NULL;
	}

	liability->due =
		liability_due(
			liability->journal_credit_debit_difference_sum );

	liability->liability_account_list =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		liability_account_list_new(
			liability->journal_system_list );

	liability->journal_list_last_memo =
		/* --------------------------- */
		/* Returns heap memory or null */
		/* --------------------------- */
		journal_list_last_memo(
			liability->journal_system_list );

	return liability;
}

char *liability_entity_where(
		char *full_name,
		char *contact_key,
		char *string_in_clause,
		boolean contact_key_boolean )
{
	char *primary_where;
	static char where[ 512 ];

	if ( !full_name
	||   !string_in_clause )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: parameter is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	primary_where =
		/* --------------------- */
		/* Returns static memory */
		/* --------------------- */
		entity_primary_where(
			ENTITY_FULL_NAME_COLUMN,
			ENTITY_CONTACT_KEY_COLUMN,
			(char *)0 /* folder_name */,
			full_name,
			contact_key,
			contact_key_boolean );

	snprintf(
		where,
		sizeof ( where ),
		"%s and "
		"account in (%s)",
		primary_where,
		string_in_clause );

	return where;
}

LIABILITY *liability_account_fetch(
		char *liability_account_name,
		boolean fund_boolean,
		boolean contact_key_boolean )
{
	LIABILITY *liability;

	if ( !liability_account_name )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: liability_account_name empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	liability = liability_calloc();

	liability->account_where =
		/* -------------------------- */
		/* Returns static[128] memory */
		/* -------------------------- */
		liability_account_where(
			liability_account_name );

	liability->journal_system_list =
		journal_system_list(
			journal_system_string(
				JOURNAL_SELECT,
				JOURNAL_TABLE,
				PREDICTIVE_FUND_COLUMN,
				ENTITY_CONTACT_KEY_COLUMN,
				fund_boolean,
				contact_key_boolean,
				liability->account_where ),
			fund_boolean,
			contact_key_boolean,
			0 /* not fetch_account */,
			0 /* not fetch_subclassification */,
			0 /* not fetch_element */,
			0 /* not fetch_transaction */ );

	if ( !list_length( liability->journal_system_list ) )
	{
		free( liability );
		return NULL;
	}

	liability->journal_credit_debit_difference_sum =
		journal_credit_debit_difference_sum(
			liability->journal_system_list );

	if ( !liability->journal_credit_debit_difference_sum
	||   liability->journal_credit_debit_difference_sum < 0.0 )
	{
		list_free( liability->journal_system_list );
		free( liability );
		return NULL;
	}

	liability->due =
		liability_due(
			liability->journal_credit_debit_difference_sum );

	liability->liability_account_list =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		liability_account_list_new(
			liability->journal_system_list );

	return liability;
}

char *liability_account_where( char *liability_account_name )
{
	static char where[ 128 ];

	snprintf(
		where,
		sizeof ( where ),
		"account = '%s'",
		liability_account_name );

	return where;
}

LIABILITY *liability_calloc( void )
{
	LIABILITY *liability;

	if ( ! ( liability = calloc( 1, sizeof ( LIABILITY ) ) ) )
	{
		fprintf( stderr,
			 "ERROR in %s/%s()/%d: calloc() returned empty.\n",
			 __FILE__,
			 __FUNCTION__,
			 __LINE__ );
		exit(1 );
	}
	return liability;
}

LIABILITY_ACCOUNT_ENTITY *liability_account_entity_calloc( void )
{
	LIABILITY_ACCOUNT_ENTITY *liability_account_entity;

	if ( ! ( liability_account_entity =
			calloc( 1, sizeof ( LIABILITY_ACCOUNT_ENTITY ) ) ) )
	{
		fprintf( stderr,
			 "Error in %s/%s()/%d: calloc() returned empty.\n",
			 __FILE__,
			 __FUNCTION__,
			 __LINE__ );
		exit(1 );
	}

	return liability_account_entity;
}

LIABILITY_ACCOUNT_ENTITY *liability_account_entity_new( char *account_name )
{
	LIABILITY_ACCOUNT_ENTITY *liability_account_entity =
		liability_account_entity_calloc();

	liability_account_entity->account_name = account_name;

	return liability_account_entity;
}

LIABILITY_ACCOUNT_ENTITY *liability_account_entity_parse(
		boolean contact_key_boolean,
		char *string_input )
{
	char account_name[ 128 ];
	char full_name[ 128 ];
	char buffer[ 128 ];
	char *contact_key = {0};
	LIABILITY_ACCOUNT_ENTITY *liability_account_entity;

	if ( !string_input ) return NULL;

	/* See entity_select_string() */
	/* -------------------------- */
	piece( account_name, SQL_DELIMITER, string_input, 0 );

	liability_account_entity =
		liability_account_entity_new(
			strdup( account_name ) );

	piece( full_name, SQL_DELIMITER, string_input, 1 );

	if ( contact_key_boolean )
	{
		piece( buffer, SQL_DELIMITER, string_input, 2 );
		contact_key = strdup( buffer );
	}

	liability_account_entity->entity =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		entity_new(
			strdup( full_name ),
			contact_key,
			contact_key_boolean );

	return liability_account_entity;
}

LIST *liability_account_entity_list(
		const char *liability_account_entity_select,
		const char *liability_account_entity_table,
		boolean contact_key_boolean )
{
	char *select_string;

	if ( !appaserver_table_column_boolean(
		(char *)liability_account_entity_table,
		"account" /* column_name */ ) )
	{
		return NULL;
	}

	select_string =
		/* Returns heap memory */
		/* ------------------- */
		entity_select_string(
			liability_account_entity_select /* ENTITY_SELECT */,
			ENTITY_CONTACT_KEY_COLUMN,
			contact_key_boolean );

	return
	liability_account_entity_system_list(
		contact_key_boolean,
		/* --------------------- */
		/* Returns static memory */
		/* --------------------- */
		liability_account_entity_system_string(
			liability_account_entity_table,
			select_string ) );
}

char *liability_account_entity_system_string(
		const char *table,
		char *select_string )
{
	static char system_string[ 128 ];

	snprintf(
		system_string,
		sizeof ( system_string ),
		"select.sh \"%s\" %s",
		select_string,
		table );

	return system_string;
}

LIST *liability_account_entity_system_list(
		boolean contact_key_boolean,
		char *system_string )
{
	FILE *input_pipe;
	char input[ 1024 ];
	LIST *list;

	if ( !system_string )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: system_string is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	list = list_new();

	/* Safely returns */
	/* -------------- */
	input_pipe = appaserver_input_pipe( system_string );

	while ( string_input( input, input_pipe, sizeof ( input ) ) )
	{
		list_set(
			list,
			liability_account_entity_parse(
				contact_key_boolean,
				input ) );
	}

	pclose( input_pipe );
	return list;
}

LIST *liability_account_entity_account_name_list(
		LIST *liability_account_entity_list )
{
	LIABILITY_ACCOUNT_ENTITY *liability_account_entity;
	LIST *account_name_list;

	account_name_list = list_new();

	if ( list_rewind( liability_account_entity_list ) )
	do {
		liability_account_entity =
			list_get(
				liability_account_entity_list );

		if ( !liability_account_entity->account_name )
		{
			fprintf(stderr,
			"ERROR in %s/%s()/%d: account_name is empty.\n",
				__FILE__,
				__FUNCTION__,
				__LINE__ );
			exit( 1 );
		}

		list_set(
			account_name_list,
			liability_account_entity->account_name );

	} while ( list_next( liability_account_entity_list ) );

	return account_name_list;
}

LIABILITY_ACCOUNT_ENTITY *liability_account_entity_seek(
			char *account_name,
			LIST *liability_account_entity_list )
{
	LIABILITY_ACCOUNT_ENTITY *liability_account_entity;

	if ( !account_name )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: account_name is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	if ( list_rewind( liability_account_entity_list ) )
	do {
		liability_account_entity =
			list_get(
				liability_account_entity_list );

		if ( string_strcmp(
			liability_account_entity->account_name,
			account_name ) == 0 )
		{
			return liability_account_entity;
		}

	} while ( list_next( liability_account_entity_list ) );

	return (LIABILITY_ACCOUNT_ENTITY *)0;
}

ENTITY *liability_account_entity(
			LIST *liability_account_entity_list,
			char *account_name )
{
	LIABILITY_ACCOUNT_ENTITY *liability_account_entity;

	if ( list_rewind( liability_account_entity_list ) )
	do {
		liability_account_entity =
			list_get(
				liability_account_entity_list );

		if ( string_strcmp( 
			liability_account_entity->account_name,
			account_name ) == 0 )
		{
			return liability_account_entity->entity;
		}

	} while ( list_next( liability_account_entity_list ) );

	return (ENTITY *)0;
}

char *liability_payment_credit_account_name(
		int starting_check_number,
		char *cash_account_name,
		char *account_uncleared_checks_string )
{
	char *account_name;

	if ( starting_check_number )
		account_name = account_uncleared_checks_string;
	else
		account_name = cash_account_name;

	if ( !account_name
	||   !*account_name
	||   strcmp( account_name, "account" ) == 0
	||   strcmp( account_name, "select" ) == 0 )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"Please choose an account." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	return account_name;
}

LIABILITY_ENTITY *liability_entity_account_name_new(
		char *account_name,
		ENTITY *entity,
		boolean fund_boolean,
		boolean contact_key_boolean )
{
	LIABILITY_ENTITY *liability_entity;

	if ( !account_name
	||   !entity )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: parameter is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	liability_entity = liability_entity_calloc();
	liability_entity->entity = entity;

	if ( ! ( liability_entity->liability =
			liability_account_fetch(
				account_name,
				fund_boolean,
				contact_key_boolean ) ) )
	{
		free( liability_entity );
		return NULL;
	}

	liability_entity->amount_due =
		liability_entity_amount_due(
			liability_entity->liability,
			(RECEIVABLE *)0 /* receivable */ );

	liability_entity->distinct_account_name_list =
		liability_entity_distinct_account_name_list(
			liability_entity->
				liability->
				liability_account_list->
				list
				/* liability_account_list */ );

	if ( list_length(
		liability_entity->distinct_account_name_list ) == 1 )
	{
		liability_entity->single_account_name =
			list_first(
				liability_entity->distinct_account_name_list );
	}

	return liability_entity;
}

LIABILITY_ENTITY *liability_entity_account_list_new(
		LIST *account_current_liability_name_list,
		LIST *account_receivable_name_list,
		boolean fund_boolean,
		boolean contact_key_boolean,
		ENTITY *entity )
{
	LIABILITY_ENTITY *liability_entity;

	if ( !entity )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: entity is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	if ( !list_length( account_current_liability_name_list ) )
		return (LIABILITY_ENTITY *)0;

	liability_entity = liability_entity_calloc();
	liability_entity->entity = entity;

	if ( ! ( liability_entity->liability =
			liability_entity_fetch(
				entity->full_name,
				entity->contact_key,
				fund_boolean,
				contact_key_boolean,
				account_current_liability_name_list ) ) )
	{
		free( liability_entity );
		return NULL;
	}

	if ( list_length( account_receivable_name_list ) )
	{
		liability_entity->receivable =
			receivable_fetch(
				entity->full_name,
				entity->contact_key,
				fund_boolean,
				contact_key_boolean,
				account_receivable_name_list );
	}

	liability_entity->amount_due =
		liability_entity_amount_due(
			liability_entity->liability,
			liability_entity->receivable );

	liability_entity->distinct_account_name_list =
		liability_entity_distinct_account_name_list(
			liability_entity->
				liability->
				liability_account_list->
				list
				/* liability_account_list */ );

	if ( list_length(
		liability_entity->distinct_account_name_list ) == 1 )
	{
		liability_entity->single_account_name =
			list_first(
				liability_entity->distinct_account_name_list );
	}

	return liability_entity;
}

double liability_entity_amount_due(
		LIABILITY *liability,
		RECEIVABLE *receivable )
{
	double amount_due;

	if ( !liability ) return 0.0;

	if ( ! ( amount_due = liability->journal_credit_debit_difference_sum ) )
	{
		return 0.0;
	}

	if ( receivable )
	{
		amount_due -= receivable->journal_debit_credit_difference_sum;
	}

	return amount_due;
}

LIABILITY_ENTITY *liability_entity_calloc( void )
{
	LIABILITY_ENTITY *liability_entity;

	if ( ! ( liability_entity = calloc( 1, sizeof ( LIABILITY_ENTITY ) ) ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: calloc() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	return liability_entity;
}

LIABILITY_PAYMENT *liability_payment_new(
		char *application_name,
		char *fund_name,
		char *cash_account_name,
		double dialog_box_payment_amount,
		int starting_check_number,
		char *dialog_box_memo,
		char *data_directory,
		char *process_name,
		char *session_key,
		LIST *entity_full_street_list )
{
	LIABILITY_PAYMENT *liability_payment;

	if ( !application_name
	||   !cash_account_name
	||   !data_directory
	||   !process_name
	||   !session_key )
	{
		char message[ 128 ];

		sprintf(message, "parameter is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	liability_payment = liability_payment_calloc();

	if ( !list_length( entity_full_street_list ) )
	{
		liability_payment->error_message =
			liability_payment_error_message(
				"Please select an entity." );

		return liability_payment;
	}

	liability_payment->transaction_memo =
		/* --------------------- */
		/* Returns static memory */
		/* --------------------- */
		transaction_memo( dialog_box_memo );

	if ( list_length( entity_full_street_list ) > 1
	&& (  dialog_box_payment_amount
	||    *liability_payment->transaction_memo ) )
	{
		liability_payment->error_message =
			liability_payment_error_message(
			"Please choose only one entity for this option." );

		return liability_payment;
	}

	liability_payment->liability_calculate =
		liability_calculate_new();

	if ( !liability_payment->liability_calculate )
	{
		liability_payment->error_message =
			liability_payment_error_message(
				"No liabilities due." );

		return liability_payment;
	}

	liability_payment->entity_list =
		liability_payment_entity_list(
			entity_full_street_list,
			liability_payment->
				liability_calculate->
				liability_entity_list );

	if ( !list_length( liability_payment->entity_list ) )
	{
		liability_payment->error_message =
			liability_payment_error_message(
				"Could not fulfill the liabilities." );

		return liability_payment;
	}

	if ( starting_check_number )
	{
		liability_payment->check_list =
			check_list_new(
				application_name,
				dialog_box_payment_amount,
				starting_check_number,
				liability_payment->transaction_memo,
				data_directory,
				process_name,
				session_key,
				liability_payment->entity_list );
	}

	liability_payment->credit_account_name =
		liability_payment_credit_account_name(
			starting_check_number,
			cash_account_name,
			account_uncleared_checks_string(
				ACCOUNT_UNCLEARED_CHECKS_KEY,
				__FUNCTION__ ) );

	liability_payment->liability_transaction_list =
		liability_transaction_list_new(
			fund_name,
			dialog_box_payment_amount,
			starting_check_number,
			liability_payment->transaction_memo,
			liability_payment->entity_list,
			liability_payment->credit_account_name );

	if ( !liability_payment->liability_transaction_list )
	{
		liability_payment->error_message =
			liability_payment_error_message(
				"Could not generate the transactions." );

		return liability_payment;
	}

	return liability_payment;
}

LIABILITY_PAYMENT *liability_payment_calloc( void )
{
	LIABILITY_PAYMENT *liability_payment;

	if ( ! ( liability_payment =
			calloc( 1, sizeof ( LIABILITY_PAYMENT ) ) ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: calloc() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	return liability_payment;
}

LIABILITY_ACCOUNT *liability_account_getset(
		LIST *list,
		char *account_name )
{
	LIABILITY_ACCOUNT *liability_account;

	if ( !list
	||   !account_name )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: parameter is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	if ( list_rewind( list ) )
	do {
		liability_account = list_get( list );

		if ( strcmp(
			account_name,
			liability_account->account_name ) == 0 )
		{
			return liability_account;
		}

	} while ( list_next( list ) );

	liability_account =
		liability_account_new(
			account_name );

	list_set(
		list,
		liability_account );

	return liability_account;
}

LIABILITY_ACCOUNT *liability_account_new( char *account_name )
{
	LIABILITY_ACCOUNT *liability_account;

	if ( !account_name )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: account_name is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	liability_account = liability_account_calloc();
	liability_account->account_name = account_name;

	return liability_account;
}

LIABILITY_ACCOUNT *liability_account_calloc( void )
{
	LIABILITY_ACCOUNT *liability_account;

	if ( ! ( liability_account =
			calloc( 1, sizeof ( LIABILITY_ACCOUNT ) ) ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: calloc() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	return liability_account;
}

LIABILITY_ACCOUNT_LIST *liability_account_list_new(
			LIST *journal_system_list )
{
	LIABILITY_ACCOUNT_LIST *liability_account_list;
	JOURNAL *journal;
	LIABILITY_ACCOUNT *liability_account;

	liability_account_list = liability_account_list_calloc();
	liability_account_list->list = list_new();

	if ( list_rewind( journal_system_list ) )
	do {
		journal = list_get( journal_system_list );

		liability_account =
			/* -------------- */
			/* Safely returns */
			/* -------------- */
			liability_account_getset(
				liability_account_list->list,
				journal->account_name );

		if ( journal->credit_amount )
		{
			liability_account->credit_amount +=
				journal->credit_amount;
		}
		else
		{
			liability_account->credit_amount -=
				journal->debit_amount;
		}

	} while( list_next( journal_system_list ) );

	if ( !list_length( liability_account_list->list ) )
	{
		list_free( liability_account_list->list );
		liability_account_list->list = NULL;
	}

	return liability_account_list;
}

LIABILITY_ACCOUNT_LIST *
	liability_account_list_calloc(
			void )
{
	LIABILITY_ACCOUNT_LIST *liability_account_list;

	if ( ! ( liability_account_list =
			calloc( 1,
				sizeof ( LIABILITY_ACCOUNT_LIST ) ) ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: calloc() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	return liability_account_list;
}

LIABILITY_CALCULATE *liability_calculate_new( void )
{
	LIABILITY_CALCULATE *liability_calculate;

	liability_calculate = liability_calculate_calloc();

	liability_calculate->entity_contact_key_boolean =
		entity_contact_key_boolean(
			ENTITY_TABLE,
			ENTITY_CONTACT_KEY_COLUMN );

	liability_calculate->liability_account_entity_list =
		liability_account_entity_list(
			LIABILITY_ACCOUNT_ENTITY_SELECT,
			LIABILITY_ACCOUNT_ENTITY_TABLE,
			liability_calculate->entity_contact_key_boolean );

	liability_calculate->exclude_account_name_list =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		liability_account_entity_account_name_list(
			liability_calculate->
				liability_account_entity_list );

	list_set(
		liability_calculate->exclude_account_name_list,
		ACCOUNT_UNCLEARED_CHECKS );

	liability_calculate->account_current_liability_name_list =
		account_current_liability_name_list(
			ACCOUNT_TABLE,
			SUBCLASSIFICATION_CURRENT_LIABILITY,
			ACCOUNT_CREDIT_CARD_KEY,
			liability_calculate->exclude_account_name_list );

	liability_calculate->journal_account_distinct_entity_list =
		journal_account_distinct_entity_list(
			JOURNAL_TABLE,
			liability_calculate->
				account_current_liability_name_list
					/* account_name_list */ );

	liability_calculate->account_receivable_name_list =
		account_receivable_name_list(
			ACCOUNT_TABLE,
			SUBCLASSIFICATION_RECEIVABLE );

	if ( ! ( liability_calculate->entity_self =
			entity_self_fetch(
				liability_calculate->
					entity_contact_key_boolean,
				0 /* not fetch_entity_boolean */ ) ) )
	{
		fprintf(stderr,
		"ERROR in %s/%s()/%d: entity_self_fetch() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	liability_calculate->liability_entity_list = list_new();

	liability_calculate->predictive_fund_boolean =
		predictive_fund_boolean(
			PREDICTIVE_FUND_TABLE,
			PREDICTIVE_FUND_COLUMN );

	if ( list_length(
		liability_calculate->
			liability_account_entity_list ) )
	{
		list_set_list(
			liability_calculate->liability_entity_list,
			liability_entity_account_list(
				liability_calculate->
					liability_account_entity_list,
				liability_calculate->
					predictive_fund_boolean,
				liability_calculate->
					entity_contact_key_boolean ) );
	}

	if ( list_length(
		liability_calculate->
			journal_account_distinct_entity_list ) )
	{
		list_set_list(
			liability_calculate->liability_entity_list,
			liability_entity_distinct_entity_list(
				liability_calculate->
					account_current_liability_name_list,
				liability_calculate->
					journal_account_distinct_entity_list,
				liability_calculate->
					account_receivable_name_list,
				liability_calculate->predictive_fund_boolean,
				liability_calculate->entity_contact_key_boolean,
				liability_calculate->
					entity_self ) );
	}

	if ( !list_length( liability_calculate->liability_entity_list ) )
	{
		free( liability_calculate );
		return NULL;
	}
	else
	{
		return liability_calculate;
	}
}

LIABILITY_CALCULATE *liability_calculate_calloc( void )
{
	LIABILITY_CALCULATE *liability_calculate;

	if ( ! ( liability_calculate =
			calloc( 1, sizeof ( LIABILITY_CALCULATE ) ) ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: calloc() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	return liability_calculate;
}

LIABILITY_JOURNAL_LIST *liability_journal_list_new(
		double dialog_box_payment_amount,
		char *liability_payment_credit_account_name,
		LIABILITY_ENTITY *liability_entity )
{
	LIABILITY_JOURNAL_LIST *liability_journal_list;
	LIABILITY_ACCOUNT *liability_account;

	if ( !liability_payment_credit_account_name
	||   !liability_entity
	||   !liability_entity->liability
	||   !liability_entity->liability->liability_account_list
	||   !list_rewind(
		liability_entity->
			liability->
			liability_account_list->
			list ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: parameter is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	liability_journal_list = liability_journal_list_calloc();
	liability_journal_list->journal_list = list_new();

	liability_journal_list->transaction_amount =
		liability_journal_list_transaction_amount(
			dialog_box_payment_amount,
			liability_entity->amount_due );

	if ( !liability_journal_list->transaction_amount )
	{
		fprintf(stderr,
"ERROR in %s/%s()/%d: liability_journal_list->transaction_amount is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	list_set(
		liability_journal_list->journal_list,
		journal_credit_new(
			liability_payment_credit_account_name,
			liability_journal_list->
				transaction_amount ) );

	do {
		liability_account =
			list_get(
				liability_entity->
					liability->
					liability_account_list->
					list );

		if ( !liability_account->credit_amount ) continue;

		list_set(
			liability_journal_list->journal_list,
			journal_debit_new(
				liability_account->account_name,
				(dialog_box_payment_amount)
					? dialog_box_payment_amount
					: liability_account->credit_amount ) );

		if ( liability_entity->receivable
		&&   liability_entity->receivable->receivable_account_list
		&&   list_rewind(
			liability_entity->
				receivable->
				receivable_account_list->
				list ) )
		{
			RECEIVABLE_ACCOUNT *receivable_account;

			do {
				receivable_account =
					list_get(
						liability_entity->
						       receivable->
						       receivable_account_list->
						       list );

				list_set(
					liability_journal_list->journal_list,
					journal_credit_new(
						receivable_account->
							account_name,
						receivable_account->
							debit_amount ) );

			} while ( list_next(
					liability_entity->
						receivable->
						receivable_account_list->
						list ) );
		}

	} while ( list_next(
			liability_entity->
				liability->
				liability_account_list->
				list ) );

	return liability_journal_list;
}

LIABILITY_JOURNAL_LIST *liability_journal_list_calloc( void )
{
	LIABILITY_JOURNAL_LIST *liability_journal_list;

	if ( ! ( liability_journal_list =
			calloc( 1, sizeof ( LIABILITY_JOURNAL_LIST ) ) ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: calloc() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	return liability_journal_list;
}

double liability_journal_list_transaction_amount(
		double dialog_box_payment_amount,
		double liability_entity_amount_due )
{
	if ( dialog_box_payment_amount )
		return dialog_box_payment_amount;
	else
		return liability_entity_amount_due;
}

LIABILITY_TRANSACTION_LIST *
	liability_transaction_list_new(
		char *fund_name,
		double dialog_box_payment_amount,
		int starting_check_number,
		char *transaction_memo,
		LIST *liability_payment_entity_list,
		char *credit_account_name )
{
	LIABILITY_TRANSACTION_LIST *liability_transaction_list;
	LIABILITY_ENTITY *liability_entity;

	if ( dialog_box_payment_amount
	&& list_length( liability_payment_entity_list ) > 1 )
	{
		return (LIABILITY_TRANSACTION_LIST *)0;
	}

	if ( !list_rewind( liability_payment_entity_list ) )
	{
		return (LIABILITY_TRANSACTION_LIST *)0;
	}

	liability_transaction_list = liability_transaction_list_calloc();

	liability_transaction_list->list = list_new();

	liability_transaction_list->transaction_date_time =
		date_now_new(
			date_utc_offset() );

	do {
		liability_entity = list_get( liability_payment_entity_list );

		list_set(
			liability_transaction_list->list,
			liability_transaction_new(
				fund_name,
				dialog_box_payment_amount,
				starting_check_number
					/* check_number */,
				transaction_memo,
				credit_account_name,
				liability_entity,
				liability_transaction_list->
					transaction_date_time ) );

		if ( starting_check_number )
		{
			starting_check_number++;
		}

		date_increment_seconds(
			liability_transaction_list->transaction_date_time,
			1 );

	} while ( list_next( liability_payment_entity_list ) );

	return liability_transaction_list;
}

LIABILITY_TRANSACTION_LIST *
	liability_transaction_list_calloc(
		void )
{
	LIABILITY_TRANSACTION_LIST *liability_transaction_list;

	if ( ! ( liability_transaction_list =
			calloc( 1, sizeof ( LIABILITY_TRANSACTION_LIST ) ) ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: calloc() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	return liability_transaction_list;
}

LIABILITY_TRANSACTION *liability_transaction_new(
		char *fund_name,
		double dialog_box_payment_amount,
		int check_number,
		char *transaction_memo,
		char *credit_account_name,
		LIABILITY_ENTITY *liability_entity,
		DATE *transaction_date_time )
{
	LIABILITY_TRANSACTION *liability_transaction;

	if ( !transaction_memo
	||   !credit_account_name
	||   !liability_entity
	||   !liability_entity->entity
	||   !transaction_date_time )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: parameter is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	liability_transaction = liability_transaction_calloc();

	liability_transaction->liability_journal_list =
		liability_journal_list_new(
			dialog_box_payment_amount,
			credit_account_name,
			liability_entity );

	if ( !liability_transaction->liability_journal_list
	||   !liability_transaction->
		liability_journal_list->
		transaction_amount )
	{
		free( liability_transaction );
		return NULL;
	}

	liability_transaction->transaction =
		transaction_entity_new(
			fund_name,
			liability_entity->entity,
			date_display_19( transaction_date_time ),
			liability_transaction->
				liability_journal_list->
				transaction_amount,
			check_number,
			(*transaction_memo)
				? transaction_memo
				: LIABILITY_TRANSACTION_MEMO,
			liability_transaction->
				liability_journal_list->
				journal_list );

	return liability_transaction;
}

LIABILITY_TRANSACTION *liability_transaction_calloc( void )
{
	LIABILITY_TRANSACTION *liability_transaction;

	if ( ! ( liability_transaction =
			calloc( 1, sizeof ( LIABILITY_TRANSACTION ) ) ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: calloc() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	return liability_transaction;
}

void liability_transaction_list_insert(
		LIABILITY_TRANSACTION_LIST *
			liability_transaction_list )
{
	if ( !liability_transaction_list )
	{
		fprintf(stderr,
		"ERROR in %s/%s()/%d: liability_transaction_list is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	if ( !list_length( liability_transaction_list->list ) ) return;

	/* May reset transaction_date_time */
	/* ------------------------------- */
	transaction_list_insert(
		liability_transaction_list_extract(
			liability_transaction_list->list ),
		1 /* insert_journal_list_boolean */ );
}

LIST *liability_transaction_list_extract( LIST *list )
{
	LIST *transaction_list;
	LIABILITY_TRANSACTION *liability_transaction;

	if ( !list_rewind( list ) ) return (LIST *)0;

	transaction_list = list_new();

	do {
		liability_transaction = list_get( list );

		list_set(
			transaction_list,
			liability_transaction->transaction );

	} while ( list_next( list ) );

	return transaction_list;
}

void liability_transaction_list_html_display(
		LIABILITY_TRANSACTION_LIST *
			liability_transaction_list )
{
	if ( !liability_transaction_list )
	{
		fprintf(stderr,
		"ERROR in %s/%s()/%d: liability_transaction_list is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	if ( !list_length( liability_transaction_list->list ) ) return;

	transaction_list_html_display(
		liability_transaction_list_extract(
			liability_transaction_list->list ) );
}

void liability_calculate_stdout(
		boolean contact_key_boolean,
		LIST *liability_entity_list )
{
	LIABILITY_ENTITY *liability_entity;

	if ( list_rewind( liability_entity_list ) )
	do {
		liability_entity =
			list_get(
				liability_entity_list );

		if ( !float_virtually_same(
				liability_entity->amount_due,
				0.0 )
		&&   liability_entity->amount_due > 0.0 )
		{
			printf(	"%s\n",
				/* -------------------------- */
				/* Returns static[128] memory */
				/* -------------------------- */
				liability_entity_display(
					contact_key_boolean,
					liability_entity ) );
		}

	} while ( list_next( liability_entity_list ) );
}

char *liability_entity_display(
		boolean contact_key_boolean,
		LIABILITY_ENTITY *liability_entity )
{
	static char display[ 128 ];

	if ( !liability_entity )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: liability_entity is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	snprintf(
		display,
		sizeof ( display ),
		"%s [%.2lf]",
		/* --------------------- */
		/* Returns static memory */
		/* --------------------- */
		entity_name_display(
			SQL_DELIMITER,
			liability_entity->
				entity->
				full_name,
			liability_entity->
				entity->
				contact_key,
			contact_key_boolean ),
		liability_entity->amount_due );

	return display;
}

char *liability_payment_error_message( const char *message )
{
	return (char *)message;
}

LIST *liability_entity_account_list(
		LIST *liability_account_entity_list,
		boolean fund_boolean,
		boolean contact_key_boolean )
{
	LIST *liability_entity_list = list_new();
	LIABILITY_ACCOUNT_ENTITY *liability_account_entity;
	LIABILITY_ENTITY *liability_entity;

	if ( list_rewind( liability_account_entity_list ) )
	do {
		liability_account_entity =
			list_get(
				liability_account_entity_list );

		if ( !liability_account_entity->account_name
		||   !liability_account_entity->entity )
		{
			continue;
		}

		liability_entity =
			liability_entity_account_name_new(
				liability_account_entity->account_name,
				liability_account_entity->entity,
				fund_boolean,
				contact_key_boolean );

		if ( liability_entity )
		{
			list_set(
				liability_entity_list,
				liability_entity );
		}

	} while ( list_next( liability_account_entity_list ) );

	if ( !list_length( liability_entity_list ) )
	{
		list_free( liability_entity_list );
		liability_entity_list = NULL;
	}

	return liability_entity_list;
}

LIST *liability_entity_distinct_entity_list(
		LIST *account_current_liability_name_list,
		LIST *journal_account_distinct_entity_list,
		LIST *account_receivable_name_list,
		boolean fund_boolean,
		boolean contact_key_boolean,
		ENTITY_SELF *entity_self )
{
	ENTITY *entity;
	LIABILITY_ENTITY *liability_entity;
	LIST *liability_entity_list;

	if ( !entity_self )
	{
		char message[ 128 ];

		sprintf(message, "entity_self is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	if ( !list_length( account_current_liability_name_list )
	||   !list_rewind( journal_account_distinct_entity_list ) )
	{
		return (LIST *)0;
	}

	liability_entity_list = list_new();

	do {
		entity =
			list_get(
				journal_account_distinct_entity_list );

		if ( entity_match_boolean(
			entity_self->full_name,
			entity_self->contact_key,
			entity->full_name,
			entity->contact_key ) )
		{
			continue;
		}

		if ( ( liability_entity =
				liability_entity_account_list_new(
					account_current_liability_name_list,
					account_receivable_name_list,
					fund_boolean,
					contact_key_boolean,
					entity ) ) )
		{
			list_set( liability_entity_list, liability_entity );
		}

	} while ( list_next( journal_account_distinct_entity_list ) );

	return liability_entity_list;
}

LIABILITY_ENTITY *liability_entity_seek(
		char *full_name,
		char *contact_key,
		LIST *liability_entity_list )
{
	LIABILITY_ENTITY *liability_entity;

	if ( list_rewind( liability_entity_list ) )
	do {
		liability_entity =
			list_get(
				liability_entity_list );

		if ( !liability_entity->entity )
		{
			fprintf(stderr,
		"ERROR in %s/%s()/%d: liability_entity->entity is empty.\n",
				__FILE__,
				__FUNCTION__,
				__LINE__ );
			exit( 1 );
		}

		if ( entity_match_boolean(
			full_name,
			contact_key,
			liability_entity->entity->full_name,
			liability_entity->entity->contact_key ) )
		{
			return liability_entity;
		}

	} while ( list_next( liability_entity_list ) );

	return NULL;
}

LIST *liability_payment_entity_list(
		LIST *entity_full_street_list,
		LIST *liability_entity_list )
{
	ENTITY *entity;
	LIABILITY_ENTITY *liability_entity;
	LIST *entity_list = list_new();

	if ( list_rewind( entity_full_street_list ) )
	do {
		entity = list_get( entity_full_street_list );

		if ( ! ( liability_entity =
				liability_entity_seek(
					entity->full_name,
					entity->contact_key,
					liability_entity_list ) ) )
		{
			fprintf(stderr,
	"ERROR in %s/%s()/%d: liability_entity_seek(%s) returned empty.\n",
				__FILE__,
				__FUNCTION__,
				__LINE__,
				entity->full_name );
			exit( 1 );
		}

		list_set(
			entity_list,
			liability_entity );

	} while ( list_next( entity_full_street_list ) );

	if ( !list_length( entity_list ) )
	{
		list_free( entity_list );
		entity_list = NULL;
	}

	return entity_list;
}

double liability_due( double journal_credit_debit_difference_sum )
{
	return journal_credit_debit_difference_sum;
}

LIST *liability_entity_distinct_account_name_list(
		LIST *liability_account_list )
{
	LIST *list = list_new();
	LIABILITY_ACCOUNT *liability_account;

	if ( list_rewind( liability_account_list ) )
	do {
		liability_account =
			list_get(
				liability_account_list );

		list_set_unique(
			list,
			liability_account->account_name );

	} while ( list_next( liability_account_list ) );

	if ( !list_length( list ) )
	{
		list_free( list );
		list = NULL;
	}

	return list;
}

