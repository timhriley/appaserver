/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/src_predictive/feeder_transaction.c			*/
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
#include "appaserver.h"
#include "column.h"
#include "float.h"
#include "sql.h"
#include "sed.h"
#include "environ.h"
#include "process.h"
#include "application_constant.h"
#include "appaserver_error.h"
#include "appaserver_parameter.h"
#include "feeder_transaction.h"

FEEDER_TRANSACTION *feeder_transaction_calloc( void )
{
	FEEDER_TRANSACTION *feeder_transaction;

	if ( ! ( feeder_transaction =
			calloc( 1, sizeof ( FEEDER_TRANSACTION ) ) ) )
	{
		char message[ 128 ];

		sprintf(message, "calloc() returned empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	return feeder_transaction;
}

FEEDER_TRANSACTION *feeder_transaction_new(
		char *fund_name,
		char *feeder_account_name,
		FEEDER_PHRASE *feeder_phrase_seek,
		LIABILITY_ENTITY *liability_entity,
		RECEIVABLE_ENTITY *receivable_entity,
		double amount,
		char *transaction_date_time,
		char *memo )
{
	FEEDER_TRANSACTION *feeder_transaction;
	char *debit_account_name;
	char *credit_account_name;

	if ( !feeder_account_name
	||   float_money_virtually_zero( amount )
	||   !transaction_date_time )
	{
		char message[ 128 ];

		sprintf(message, "parameter is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	if ( !feeder_phrase_seek
	&&   !liability_entity
	&&   !receivable_entity )
	{
		char message[ 1024 ];

		snprintf(
			message,
			sizeof ( message ),
			"all parameters are empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	if ( liability_entity && !liability_entity->entity )
	{
		char message[ 1024 ];

		snprintf(
			message,
			sizeof ( message ),
			"liability_entity->entity is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	if ( receivable_entity && !receivable_entity->entity )
	{
		char message[ 1024 ];

		snprintf(
			message,
			sizeof ( message ),
			"receivable_entity->entity is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	feeder_transaction = feeder_transaction_calloc();

	feeder_transaction->nominal_account_name =
		/* ---------------------------------- */
		/* Returns a component of a parameter */
		/* ---------------------------------- */
		feeder_transaction_nominal_account_name(
			feeder_phrase_seek,
			liability_entity,
			receivable_entity );

	if ( amount < 0.0 )
	{
		debit_account_name =
			feeder_transaction->nominal_account_name;

		credit_account_name = feeder_account_name;

		amount = -amount;
	}
	else
	{
		debit_account_name = feeder_account_name;

		credit_account_name =
			feeder_transaction->nominal_account_name;
	}

	if ( !debit_account_name )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"debit_account_name is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	if ( !credit_account_name )
	{
		char message[ 128 ];

		snprintf(
			message,
			sizeof ( message ),
			"credit_account_name is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	feeder_transaction->full_name =
		feeder_transaction_full_name(
			feeder_phrase_seek,
			liability_entity,
			receivable_entity );

	feeder_transaction->contact_key =
		feeder_transaction_contact_key(
			feeder_phrase_seek,
			liability_entity,
			receivable_entity );

	feeder_transaction->transaction =
		transaction_binary(
			fund_name,
			feeder_transaction->full_name,
			feeder_transaction->contact_key,
			transaction_date_time,
			amount /* transaction_amount */,
			memo,
			debit_account_name,
			credit_account_name );

	if ( !feeder_transaction->transaction )
	{
		char message[ 128 ];

		sprintf(message,
			"transaction_binary(%s/%.2lf) returned empty.",
			transaction_date_time,
			amount );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	return feeder_transaction;
}

char *feeder_transaction_nominal_account_name(
		FEEDER_PHRASE *feeder_phrase_seek,
		LIABILITY_ENTITY *liability_entity,
		RECEIVABLE_ENTITY *receivable_entity )
{
	char *account_name;

	if ( !feeder_phrase_seek
	&&   !liability_entity
	&&   !receivable_entity )
	{
		char message[ 1024 ];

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

	if ( feeder_phrase_seek )
		account_name =
			feeder_phrase_seek->
				nominal_account;
	else
	if ( liability_entity )
		account_name =
			liability_entity->
				single_account_name;
	else
		account_name =
			receivable_entity->
				single_account_name;

	return account_name;
}

char *feeder_transaction_full_name(
		FEEDER_PHRASE *feeder_phrase_seek,
		LIABILITY_ENTITY *liability_entity,
		RECEIVABLE_ENTITY *receivable_entity )
{
	char *full_name;

	if ( !feeder_phrase_seek
	&&   !liability_entity
	&&   !receivable_entity )
	{
		char message[ 1024 ];

		snprintf(
			message,
			sizeof ( message ),
			"all parameters are empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}


	if ( feeder_phrase_seek )
		full_name =
			feeder_phrase_seek->
				full_name;
	else
	if ( liability_entity )
		full_name =
			liability_entity->
				entity->
				full_name;
	else
		full_name =
			receivable_entity->
				entity->
				full_name;

	return full_name;
}

char *feeder_transaction_contact_key(
		FEEDER_PHRASE *feeder_phrase_seek,
		LIABILITY_ENTITY *liability_entity,
		RECEIVABLE_ENTITY *receivable_entity )
{
	char *contact_key = {0};;

	if ( feeder_phrase_seek )
		contact_key =
			feeder_phrase_seek->
				contact_key;
	else
	if ( liability_entity )
		contact_key =
			liability_entity->
				entity->
				contact_key;
	if ( receivable_entity )
		contact_key =
			receivable_entity->
				entity->
				contact_key;

	return contact_key;
}

FEEDER_TRANSACTION *feeder_transaction_cleared_check_new(
		char *fund_name,
		char *feeder_account_name,
		char *account_uncleared_checks_string,
		int check_number,
		double exchange_journal_amount,
		char *full_name,
		char *contact_key,
		char *feeder_row_transaction_date_time )
{
	FEEDER_TRANSACTION *feeder_transaction;

	if ( !feeder_account_name
	||   !account_uncleared_checks_string
	||   !check_number
	||   float_money_virtually_zero( exchange_journal_amount )
	||   !full_name
	||   !feeder_row_transaction_date_time )
	{
		char message[ 1024 ];

		snprintf(
			message,
			sizeof ( message ),
			"parameter is empty: %x, %x, %d, %.2lf, %x, %x",
			(unsigned int)(long)feeder_account_name,
			(unsigned int)(long)account_uncleared_checks_string,
			check_number,
			exchange_journal_amount,
			(unsigned int)(long)full_name,
			(unsigned int)(long)feeder_row_transaction_date_time );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	feeder_transaction = feeder_transaction_calloc();

	feeder_transaction->transaction =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		transaction_binary(
			fund_name,
			full_name,
			contact_key,
			feeder_row_transaction_date_time,
			-exchange_journal_amount
				/* transaction_amount */,
			FEEDER_TRANSACTION_CLEARED_CHECK_MEMO,
			account_uncleared_checks_string
				/* debit_account_name */,
			feeder_account_name
				/* credit_account_name */ );

	feeder_transaction->transaction->check_number = check_number;

	return feeder_transaction;
}

