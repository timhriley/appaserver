/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/src_predictive/receivable.c				*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software. Visit appaserver.org	*/
/* -------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "timlib.h"
#include "String.h"
#include "appaserver_error.h"
#include "sql.h"
#include "entity.h"
#include "predictive.h"
#include "journal.h"
#include "receivable.h"

RECEIVABLE *receivable_calloc( void )
{
	RECEIVABLE *receivable;

	if ( ! ( receivable = calloc( 1, sizeof ( RECEIVABLE ) ) ) )
	{
		fprintf( stderr,
			 "ERROR in %s/%s()/%d: calloc() returned empty.\n",
			 __FILE__,
			 __FUNCTION__,
			 __LINE__ );
		exit( 1 );
	}

	return receivable;
}

RECEIVABLE *receivable_fetch(
		char *full_name,
		char *contact_key,
		boolean fund_boolean,
		boolean contact_key_boolean,
		LIST *account_receivable_name_list )
{
	RECEIVABLE *receivable;
	char *in_clause;
	char *where;
	char *system_string;

	if ( !full_name
	||   !list_length( account_receivable_name_list ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: parameter is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	receivable = receivable_calloc();

	in_clause =
		/* ------------------- */
		/* Returns heap memory */
		/* ------------------- */
		string_in_clause(
			account_receivable_name_list
				/* data_list */ );

	where =
		/* ------------------- */
		/* Returns heap memory */
		/* ------------------- */
		receivable_where(
			full_name,
			contact_key,
			contact_key_boolean,
			in_clause );

	system_string =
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
			where );

	receivable->journal_system_list =
		journal_system_list(
			system_string,
			fund_boolean,
			contact_key_boolean,
			0 /* not fetch_account */,
			0 /* not fetch_subclassification */,
			0 /* not fetch_element */,
			0 /* not fetch_transaction */ );

	free( system_string );
	free( where );
	free( in_clause );

	if ( !list_length( receivable->journal_system_list ) )
	{
		free( receivable );
		return NULL;
	}

	receivable->journal_debit_credit_difference_sum =
		journal_debit_credit_difference_sum(
			receivable->journal_system_list );

	if ( !receivable->journal_debit_credit_difference_sum
	||   receivable->journal_debit_credit_difference_sum < 0.0 )
	{
		free( receivable );
		return NULL;
	}

	receivable->expected =
		receivable_expected(
			receivable->journal_debit_credit_difference_sum );

	receivable->receivable_account_list =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		receivable_account_list_new(
			receivable->journal_system_list );

	return receivable;
}

char *receivable_where(
		char *full_name,
		char *contact_key,
		boolean contact_key_boolean,
		char *string_in_clause )
{
	char *primary_where;
	char where[ 1024 ];

	if ( !full_name
	||   !string_in_clause )
	{
		char message[ 128 ];

		sprintf(message, "parameter is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	primary_where =
		/* --------------------- */
		/* Returns static memory */
		/* --------------------- */
		entity_primary_where(
			ENTITY_FULL_NAME_COLUMN,
			ENTITY_CONTACT_KEY_COLUMN,
			(char *)0 /* table_name */,
			full_name,
			contact_key,
			contact_key_boolean );

	snprintf(
		where,
		sizeof ( where ),
		"%s and account in (%s)",
		primary_where,
		string_in_clause );

	return strdup( where );
}

RECEIVABLE_ACCOUNT *receivable_account_getset(
		LIST *list,
		char *account_name )
{
	RECEIVABLE_ACCOUNT *receivable_account;

	if ( !list
	||   !account_name )
	{
		char message[ 128 ];

		sprintf(message, "parameter is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	if ( list_rewind( list ) )
	do {
		receivable_account = list_get( list );

		if ( strcmp(
			account_name,
			receivable_account->account_name ) == 0 )
		{
			return receivable_account;
		}
	} while ( list_next( list ) );

	receivable_account =
		receivable_account_new(
			account_name );

	list_set( list, receivable_account );

	return receivable_account;
}

RECEIVABLE_ACCOUNT *receivable_account_new( char *account_name )
{
	RECEIVABLE_ACCOUNT *receivable_account;

	if ( !account_name )
	{
		char message[ 128 ];

		sprintf(message, "account_name is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	receivable_account = receivable_account_calloc();
	receivable_account->account_name = account_name;

	return receivable_account;
}

RECEIVABLE_ACCOUNT *receivable_account_calloc( void )
{
	RECEIVABLE_ACCOUNT *receivable_account;

	if ( ! ( receivable_account =
			calloc( 1, sizeof ( RECEIVABLE_ACCOUNT ) ) ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: calloc() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	return receivable_account;
}

RECEIVABLE_ACCOUNT_LIST *receivable_account_list_new(
		LIST *journal_system_list )
{
	RECEIVABLE_ACCOUNT_LIST *receivable_account_list;
	JOURNAL *journal;
	RECEIVABLE_ACCOUNT *receivable_account;

	receivable_account_list = receivable_account_list_calloc();
	receivable_account_list->list = list_new();

	if ( list_rewind( journal_system_list ) )
	do {
		journal = list_get( journal_system_list );

		receivable_account =
			/* -------------- */
			/* Safely returns */
			/* -------------- */
			receivable_account_getset(
				receivable_account_list->list,
				journal->account_name );

		if ( journal->debit_amount )
		{
			receivable_account->debit_amount +=
				journal->debit_amount;
		}
		else
		{
			receivable_account->debit_amount -=
				journal->credit_amount;
		}

	} while ( list_next( journal_system_list ) );

	if ( !list_length( receivable_account_list->list ) )
	{
		list_free( receivable_account_list->list );
		receivable_account_list->list = NULL;
	}

	return receivable_account_list;
}

RECEIVABLE_ACCOUNT_LIST *receivable_account_list_calloc( void )
{
	RECEIVABLE_ACCOUNT_LIST *receivable_account_list;

	if ( ! ( receivable_account_list =
			calloc( 1, sizeof ( RECEIVABLE_ACCOUNT_LIST ) ) ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: calloc() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	return receivable_account_list;
}

double receivable_expected( double journal_debit_credit_difference_sum )
{
	return journal_debit_credit_difference_sum;
}

char *receivable_entity_display(
		boolean contact_key_boolean,
		RECEIVABLE_ENTITY *receivable_entity )
{
	static char display[ 128 ];

	if ( !receivable_entity )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: receivable_entity is empty.\n",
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
			receivable_entity->
				entity->
				full_name,
			receivable_entity->
				entity->
				contact_key,
			contact_key_boolean ),
		receivable_entity->amount_expected );

	return display;
}

LIST *receivable_entity_distinct_entity_list(
		LIST *account_receivable_name_list,
		LIST *journal_account_distinct_entity_list,
		boolean fund_boolean,
		boolean contact_key_boolean,
		ENTITY_SELF *entity_self )
{
	ENTITY *entity;
	RECEIVABLE_ENTITY *receivable_entity;
	LIST *receivable_entity_list = list_new();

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

	if ( list_rewind( journal_account_distinct_entity_list ) )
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

		if ( ( receivable_entity =
				receivable_entity_account_list_new(
					account_receivable_name_list,
					fund_boolean,
					contact_key_boolean,
					entity ) ) )
		{
			list_set( receivable_entity_list, receivable_entity );
		}

	} while ( list_next( journal_account_distinct_entity_list ) );

	if ( !list_length( receivable_entity_list ) )
	{
		list_free( receivable_entity_list );
		receivable_entity_list = NULL;
	}

	return receivable_entity_list;
}

LIST *receivable_entity_distinct_account_name_list(
		LIST *receivable_account_list )
{
	LIST *list = list_new();
	RECEIVABLE_ACCOUNT *receivable_account;

	if ( list_rewind( receivable_account_list ) )
	do {
		receivable_account =
			list_get(
				receivable_account_list );

		list_set_unique(
			list,
			receivable_account->account_name );

	} while ( list_next( receivable_account_list ) );

	if ( !list_length( list ) )
	{
		list_free( list );
		list = NULL;
	}

	return list;
}

RECEIVABLE_ENTITY *receivable_entity_account_list_new(
		LIST *account_receivable_name_list,
		boolean fund_boolean,
		boolean contact_key_boolean,
		ENTITY *entity )
{
	RECEIVABLE_ENTITY *receivable_entity;

	if ( !entity )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: entity is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	if ( !list_length( account_receivable_name_list ) ) return NULL;

	receivable_entity = receivable_entity_calloc();
	receivable_entity->entity = entity;

	if ( ! ( receivable_entity->receivable =
			receivable_fetch(
				entity->full_name,
				entity->contact_key,
				fund_boolean,
				contact_key_boolean,
				account_receivable_name_list ) ) )
	{
		free( receivable_entity );
		return NULL;
	}

	if ( !receivable_entity->
		receivable->
		receivable_account_list )
	{
		char message[ 1024 ];

		snprintf(
			message,
			sizeof ( message ),
			"receivable_entity->receivable is incomplete." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	receivable_entity->amount_expected =
		receivable_entity_amount_expected(
			receivable_entity->receivable->expected );

	receivable_entity->distinct_account_name_list =
		receivable_entity_distinct_account_name_list(
			receivable_entity->
				receivable->
				receivable_account_list->
				list
				/* receivable_account_list */ );

	if ( list_length(
		receivable_entity->distinct_account_name_list ) == 1 )
	{
		receivable_entity->single_account_name =
			list_first(
				receivable_entity->distinct_account_name_list );
	}

	return receivable_entity;
}

double receivable_entity_amount_expected( double receivable_expected )
{
	return receivable_expected;
}

RECEIVABLE_ENTITY *receivable_entity_calloc( void )
{
	RECEIVABLE_ENTITY *receivable_entity;

	if ( ! ( receivable_entity =
			calloc( 1, sizeof ( RECEIVABLE_ENTITY ) ) ) )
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

	return receivable_entity;
}

RECEIVABLE_CALCULATE *receivable_calculate_new( void )
{
	RECEIVABLE_CALCULATE *receivable_calculate;

	receivable_calculate = receivable_calculate_calloc();

	receivable_calculate->entity_contact_key_boolean =
		entity_contact_key_boolean(
			ENTITY_TABLE,
			ENTITY_CONTACT_KEY_COLUMN );

	receivable_calculate->account_receivable_name_list =
		account_receivable_name_list(
			ACCOUNT_TABLE,
			SUBCLASSIFICATION_RECEIVABLE );

	receivable_calculate->journal_account_distinct_entity_list =
		journal_account_distinct_entity_list(
			JOURNAL_TABLE,
			receivable_calculate->
				account_receivable_name_list
					/* account_name_list */ );

	if ( ! ( receivable_calculate->entity_self =
			entity_self_fetch(
				receivable_calculate->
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

	receivable_calculate->predictive_fund_boolean =
		predictive_fund_boolean(
			PREDICTIVE_FUND_TABLE,
			PREDICTIVE_FUND_COLUMN );

	if ( list_length(
		receivable_calculate->
			journal_account_distinct_entity_list ) )
	{
		receivable_calculate->receivable_entity_list =
			receivable_entity_distinct_entity_list(
				receivable_calculate->
					account_receivable_name_list,
				receivable_calculate->
					journal_account_distinct_entity_list,
				receivable_calculate->
					predictive_fund_boolean,
				receivable_calculate->
					entity_contact_key_boolean,
				receivable_calculate->
					entity_self );
	}

	if ( !list_length( receivable_calculate->receivable_entity_list ) )
	{
		free( receivable_calculate );
		return NULL;
	}
	else
	{
		return receivable_calculate;
	}
}

RECEIVABLE_CALCULATE *receivable_calculate_calloc( void )
{
	RECEIVABLE_CALCULATE *receivable_calculate;

	if ( ! ( receivable_calculate =
			calloc( 1, sizeof ( RECEIVABLE_CALCULATE ) ) ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: calloc() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	return receivable_calculate;
}

void receivable_calculate_stderr(
		boolean contact_key_boolean,
		LIST *receivable_entity_list )
{
	RECEIVABLE_ENTITY *receivable_entity;

	if ( list_rewind( receivable_entity_list ) )
	do {
		receivable_entity =
			list_get(
				receivable_entity_list );

		if ( !float_virtually_zero(
			receivable_entity->amount_expected )
		&&   receivable_entity->amount_expected > 0.0 )
		{
			fprintf(stderr,
				"%s\n",
				/* -------------------------- */
				/* Returns static[128] memory */
				/* -------------------------- */
				receivable_entity_display(
					contact_key_boolean,
					receivable_entity ) );
		}

	} while ( list_next( receivable_entity_list ) );
}

RECEIVABLE_ENTITY *receivable_entity_seek(
		double amount_expected,
		LIST *receivable_entity_list )
{
	RECEIVABLE_ENTITY *receivable_entity;

	if ( list_rewind( receivable_entity_list ) )
	do {
		receivable_entity =
			list_get(
				receivable_entity_list );

		if ( float_money_virtually_same(
			amount_expected,
			receivable_entity->amount_expected ) )
		{
			return receivable_entity;
		}

	} while ( list_next( receivable_entity_list ) );

	return NULL;
}
