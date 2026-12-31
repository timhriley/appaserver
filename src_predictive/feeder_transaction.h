/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/src_predictive/feeder_transaction.h			*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software. Visit appaserver.org	*/
/* -------------------------------------------------------------------- */

#pragma once

#include "list.h"
#include "boolean.h"
#include "date.h"
#include "appaserver_user.h"
#include "html.h"
#include "transaction.h"
#include "journal.h"
#include "account.h"
#include "liability.h"
#include "receivable.h"
#include "feeder_phrase.h"
#include "feeder_transaction.h"

#define FEEDER_TRANSACTION_CLEARED_CHECK_MEMO	"Check Cleared"

typedef struct
{
	char *nominal_account_name;
	char *full_name;
	char *contact_key;
	TRANSACTION *transaction;
} FEEDER_TRANSACTION;

/* Usage */
/* ----- */
FEEDER_TRANSACTION *feeder_transaction_new(
		char *fund_name,
		char *feeder_account_name,
		FEEDER_PHRASE *feeder_phrase_seek
			/* Mutually exclusive */,
		LIABILITY_ENTITY *feeder_match_liability_entity
			/* Mutually exclusive */,
		RECEIVABLE_ENTITY *feeder_match_receivable_entity
			/* Mutually exclusive */,
		double exchange_journal_amount,
		char *transaction_date_time,
		char *memo );

/* Process */
/* ------- */
FEEDER_TRANSACTION *feeder_transaction_calloc(
		void );

/* Returns a component of a parameter */
/* ---------------------------------- */
char *feeder_transaction_full_name(
		FEEDER_PHRASE *feeder_phrase_seek,
		LIABILITY_ENTITY *feeder_match_liability_entity,
		RECEIVABLE_ENTITY *feeder_match_receivable_entity );

/* Returns a component of a parameter */
/* ---------------------------------- */
char *feeder_transaction_contact_key(
		FEEDER_PHRASE *feeder_phrase_seek,
		LIABILITY_ENTITY *feeder_match_liability_entity,
		RECEIVABLE_ENTITY *feeder_match_receivable_entity );

/* Usage */
/* ----- */

/* Returns a component of a parameter */
/* ---------------------------------- */
char *feeder_transaction_nominal_account_name(
		FEEDER_PHRASE *feeder_phrase_seek,
		LIABILITY_ENTITY *feeder_match_liability_entity,
		RECEIVABLE_ENTITY *feeder_match_receivable_entity );

/* Usage */
/* ----- */

/* Safely returns */
/* -------------- */
FEEDER_TRANSACTION *feeder_transaction_cleared_check_new(
		char *fund_name,
		char *feeder_account_name,
		char *account_uncleared_checks_string,
		int check_number,
		double exchange_journal_amount,
		char *full_name,
		char *contact_key,
		char *feeder_row_transaction_date_time );

