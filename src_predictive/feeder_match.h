/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/src_predictive/feeder_match.h			*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software. Visit appaserver.org	*/
/* -------------------------------------------------------------------- */

#pragma once

#include "list.h"
#include "boolean.h"
#include "feeder_row_exist.h"
#include "feeder_phrase.h"
#include "feeder_journal.h"
#include "liability.h"
#include "receivable.h"

typedef struct
{
	FEEDER_ROW_EXIST *feeder_row_exist_seek;
	FEEDER_JOURNAL *feeder_journal_check;
	FEEDER_JOURNAL *feeder_journal_amount;
	FEEDER_PHRASE *feeder_phrase_seek;
	LIABILITY_ENTITY *liability_entity;
	RECEIVABLE_ENTITY *receivable_entity;
	boolean non_match_boolean;
} FEEDER_MATCH;

/* Usage */
/* ----- */

/* Safely returns */
/* -------------- */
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
		LIST *receivable_entity_list );

/* Process */
/* ------- */
FEEDER_MATCH *feeder_match_calloc(
		void );

/* Usage */
/* ----- */
LIABILITY_ENTITY *feeder_match_liability_entity(
		double exchange_journal_amount,
		LIST *liability_entity_list,
		FEEDER_PHRASE *feeder_phrase_seek );

/* Usage */
/* ----- */
RECEIVABLE_ENTITY *feeder_match_receivable_entity(
		double exchange_journal_amount,
		LIST *receivable_entity_list );

