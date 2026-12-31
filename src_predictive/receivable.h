/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/src_predictive/receivable.h				*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software. Visit appaserver.org	*/
/* -------------------------------------------------------------------- */

#pragma once

#include "list.h"
#include "boolean.h"
#include "entity_self.h"

typedef struct
{
	char *account_name;
	double debit_amount;
} RECEIVABLE_ACCOUNT;

/* Usage */
/* ----- */

/* Safely returns */
/* -------------- */
RECEIVABLE_ACCOUNT *receivable_account_getset(
		LIST *list,
		char *account_name );

/* Usage */
/* ------ */

/* Safely returns */
/* -------------- */
RECEIVABLE_ACCOUNT *receivable_account_new(
		char *account_name );

/* Process */
/* ------- */
RECEIVABLE_ACCOUNT *receivable_account_calloc(
		void );

typedef struct
{
	LIST *list;
} RECEIVABLE_ACCOUNT_LIST;

/* Usage */
/* ----- */

/* Safely returns */
/* -------------- */
RECEIVABLE_ACCOUNT_LIST *receivable_account_list_new(
		LIST *journal_system_list );

/* Process */
/* ------- */
RECEIVABLE_ACCOUNT_LIST *receivable_account_list_calloc(
		void );

typedef struct
{
	LIST *journal_system_list;
	double journal_debit_credit_difference_sum;
	double expected;
	RECEIVABLE_ACCOUNT_LIST *receivable_account_list;
} RECEIVABLE;

/* Usage */
/* ----- */
RECEIVABLE *receivable_fetch(
		char *full_name,
		char *contact_key,
		boolean predictive_fund_boolean,
		boolean entity_contact_key_boolean,
		LIST *account_receivable_name_list );

/* Process */
/* ------- */
RECEIVABLE *receivable_calloc(
		void );

double receivable_expected(
		double journal_debit_credit_difference_sum );

/* Usage */
/* ----- */

/* Returns heap memory */
/* ------------------- */
char *receivable_where(
		char *full_name,
		char *contact_key,
		boolean entity_contact_key_boolean,
		char *string_in_clause );

typedef struct
{
	ENTITY *entity;
	RECEIVABLE *receivable;
	double amount_expected;
	LIST *distinct_account_name_list;
	char *single_account_name;
} RECEIVABLE_ENTITY;

/* Usage */
/* ----- */
RECEIVABLE_ENTITY *receivable_entity_account_list_new(
		LIST *account_receivable_name_list,
		boolean predictive_fund_boolean,
		boolean entity_contact_key_boolean,
		ENTITY *entity );

/* Process */
/* ------- */
RECEIVABLE_ENTITY *receivable_entity_calloc(
		void );

double receivable_entity_amount_expected(
		double receivable_expected );

LIST *receivable_entity_distinct_account_name_list(
		LIST *receivable_account_list );

/* Usage */
/* ----- */
RECEIVABLE_ENTITY *receivable_entity_seek(
		double amount_expected,
		LIST *receivable_entity_list );

/* Usage */
/* ----- */

/* Returns static[128] memory */
/* -------------------------- */
char *receivable_entity_display(
		boolean entity_contact_key_boolean,
		RECEIVABLE_ENTITY *receivable_entity );

/* Usage */
/* ----- */
LIST *receivable_entity_distinct_entity_list(
		LIST *account_receivable_name_list,
		LIST *journal_account_distinct_entity_list,
		boolean predictive_fund_boolean,
		boolean entity_contact_key_boolean,
		ENTITY_SELF *entity_self );

typedef struct
{
	boolean entity_contact_key_boolean;
	LIST *account_receivable_name_list;
	LIST *journal_account_distinct_entity_list;
	boolean predictive_fund_boolean;
	ENTITY_SELF *entity_self;
	LIST *receivable_entity_list;
} RECEIVABLE_CALCULATE;

/* Usage */
/* ----- */
RECEIVABLE_CALCULATE *receivable_calculate_new(
		void );

RECEIVABLE_CALCULATE *receivable_calculate_calloc(
		void );

/* Driver */
/* ------ */
void receivable_calculate_stdout(
		boolean entity_contact_key_boolean,
		LIST *receivable_entity_list );

