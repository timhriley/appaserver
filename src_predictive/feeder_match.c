/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/src_predictive/feeder_match.c			*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software. Visit appaserver.org	*/
/* -------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include "String.h"
#include "float.h"
#include "appaserver_error.h"
#include "feeder_match.h"

FEEDER_MATCH *feeder_match_new(
		char *feeder_account_name,
		char *financial_institution_full_name,
		char *financial_institution_contact_key,
		double exchange_journal_amount,
		char *international_date,
		int check_number,
		char *description_space_trim,
		char *description_embedded,
		LIST *feeder_phrase_list,
		LIST *feeder_row_exist_list,
		char *account_uncleared_checks_string,
		LIST *feeder_journal_list,
		LIST *liability_entity_list,
		LIST *receivable_entity_list )
{
	FEEDER_MATCH *feeder_match;

	if ( !feeder_account_name
	||   !financial_institution_full_name
	||   float_virtually_zero( exchange_journal_amount )
	||   !international_date
	||   !description_space_trim
	||   !description_embedded )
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

	feeder_match = feeder_match_calloc();

	if ( list_length( feeder_row_exist_list ) )
	{
		feeder_match->feeder_row_exist_seek =
			feeder_row_exist_seek(
				international_date,
				description_embedded,
				feeder_row_exist_list );
	}

	if ( feeder_match->feeder_row_exist_seek ) return feeder_match;

	if ( list_length( feeder_journal_list ) )
	{
		feeder_match->feeder_journal_amount =
			feeder_journal_amount_seek(
				exchange_journal_amount,
				check_number,
				feeder_journal_list );

		if ( feeder_match->feeder_journal_amount ) return feeder_match;

		if ( check_number )
		{
			feeder_match->feeder_journal_check =
				/* ------------------- */
				/* Independent of fund */
				/* ------------------- */
				feeder_journal_check_seek(
					feeder_account_name,
					account_uncleared_checks_string,
					check_number,
					exchange_journal_amount,
					feeder_journal_list );
		}

		if ( feeder_match->feeder_journal_check ) return feeder_match;
	}

	if ( list_length( feeder_phrase_list ) )
	{
		feeder_match->feeder_phrase_seek =
			feeder_phrase_seek(
				financial_institution_full_name,
				financial_institution_contact_key,
				description_space_trim,
				feeder_phrase_list );
	}

	if ( feeder_match->feeder_phrase_seek )
	{
		if ( list_length( liability_entity_list ) )
		{
			feeder_match->liability_entity =
				feeder_match_liability_entity(
					exchange_journal_amount,
					liability_entity_list,
					feeder_match->feeder_phrase_seek );

			if ( feeder_match->liability_entity )
			{
				feeder_match->feeder_phrase_seek = NULL;
			}
		}

		return feeder_match;
	}

	feeder_match->receivable_entity =
		feeder_match_receivable_entity(
			exchange_journal_amount,
			receivable_entity_list );

	if ( !feeder_match->receivable_entity )
	{
		feeder_match->non_match_boolean = 1;
	}

	return feeder_match;
}

FEEDER_MATCH *feeder_match_calloc( void )
{
	FEEDER_MATCH *feeder_match;

	if ( ! ( feeder_match = calloc( 1, sizeof ( FEEDER_MATCH ) ) ) )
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

	return feeder_match;
}

LIABILITY_ENTITY *feeder_match_liability_entity(
		double exchange_journal_amount,
		LIST *liability_entity_list,
		FEEDER_PHRASE *feeder_phrase_seek )
{
	LIABILITY_ENTITY *liability_entity;

	if ( !feeder_phrase_seek )
	{
		char message[ 1024 ];

		snprintf(
			message,
			sizeof ( message ),
			"feeder_phrase_seek is empty." );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	liability_entity =
		liability_entity_seek(
			feeder_phrase_seek->full_name,
			feeder_phrase_seek->contact_key,
			liability_entity_list );

	if ( liability_entity
	&&   liability_entity->single_account_name )
	{
		if ( float_money_virtually_same(
			-exchange_journal_amount,
			liability_entity->amount_due ) )
		{
			return liability_entity;
		}
	}

	return NULL;
}

RECEIVABLE_ENTITY *feeder_match_receivable_entity(
		double exchange_journal_amount,
		LIST *receivable_entity_list )
{
	RECEIVABLE_ENTITY *receivable_entity;

	receivable_entity =
		receivable_entity_seek(
			exchange_journal_amount
				/* amount_expected */,
			receivable_entity_list );

	if ( receivable_entity
	&&   receivable_entity->single_account_name )
	{
		return receivable_entity;
	}

	return NULL;
}
