/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/src_predictive/exchange.h				*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software. Visit appaserver.org	*/
/* -------------------------------------------------------------------- */

#pragma once

#include "list.h"
#include "boolean.h"
#include "journal.h"

#define EXCHANGE_OFX_TAG		"<OFX>"
#define EXCHANGE_ORG_TAG		"<ORG>"
#define EXCHANGE_DTPOSTED_TAG		"<DTPOSTED>"
#define EXCHANGE_STMTTRN_TAG		"<STMTTRN>"
#define EXCHANGE_STMTTRN_END_TAG	"</STMTTRN>"
#define EXCHANGE_TRNAMT_TAG		"<TRNAMT>"
#define EXCHANGE_NAME_TAG		"<NAME>"
#define EXCHANGE_MEMO_TAG		"<MEMO>"
#define EXCHANGE_BALAMT_TAG		"<BALAMT>"
#define EXCHANGE_CHECKNUM_TAG		"<CHECKNUM>"

typedef struct
{
	int check_number;
	char *description;
	double amount;
	JOURNAL *journal;
} EXCHANGE_JOURNAL;

/* Usage */
/* ----- */
EXCHANGE_JOURNAL *exchange_journal_extract(
		LIST *tag_list );

/* Usage */
/* ----- */

/* Safely returns */
/* -------------- */
EXCHANGE_JOURNAL *exchange_journal_new(
		int check_number,
		char *date_posted,
		char *amount_string,
		char *description,
		double balance );

/* Process */
/* ------- */
EXCHANGE_JOURNAL *exchange_journal_calloc(
		void );

boolean exchange_open_tag_boolean(
		const char *exchange_ofx_tag,
		LIST *exchange_file_list );

/* Returns heap memory				 */
/* Not used. Needed to fill attribute in JOURNAL */
/* --------------------------------------------- */
char *exchange_journal_transaction_date_time(
		char *date_posted );

double exchange_journal_debit_amount(
		char *amount_string );

double exchange_journal_credit_amount(
		char *amount_string );

/* Usage */
/* ----- */
LIST *exchange_journal_list(
		LIST *exchange_transaction_list );

/* Usage */
/* ----- */
double exchange_journal_begin_amount(
		LIST *exchange_journal_list
			/* Sets journal->previous_balance and balance */,
		double exchange_balance_amount );

/* Process */
/* ------- */
LIST *exchange_journal_extract_list(
		LIST *exchange_journal_list );

/* Usage */
/* ----- */
int exchange_journal_compare_function(
		EXCHANGE_JOURNAL *exchange_journal_from_list,
		EXCHANGE_JOURNAL *exchange_journal_compare );

/* Usage */
/* ----- */

/* Returns name or heap memory */
/* --------------------------- */
char *exchange_journal_description(
		char *name,
		char *memo );

/* Usage */
/* ----- */
void exchange_journal_list_raw_display(
		LIST *exchange_journal_list );

/* Process */
/* ------- */

/* Returns heap memory */
/* ------------------- */
char *exchange_journal_raw_display(
		EXCHANGE_JOURNAL *exchange_journal );

typedef struct
{
	char *exchange_format_filename;
	char *filespecification;
	char *system_string;
	LIST *file_list;
	boolean open_tag_boolean;
	char *financial_institution;
	LIST *exchange_transaction_list;
	LIST *exchange_journal_list;
	double balance_amount;
	double exchange_journal_begin_amount;
	char *minimum_date_string;
} EXCHANGE;

/* Usage */
/* ----- */

/* Safely returns */
/* -------------- */
EXCHANGE *exchange_fetch(
		char *application_name,
		char *exchange_format_filename,
		char *upload_directory );

/* Process */
/* ------- */
EXCHANGE *exchange_calloc(
		void );

/* Returns static memory */
/* --------------------- */
char *exchange_filespecification(
		char *application_name,
		char *exchange_format_filename,
		char *upload_directory );

/* Returns heap memory */
/* ------------------- */
char *exchange_minimum_date_string(
		EXCHANGE_JOURNAL *first_exchange_journal );

/* Usage */
/* ----- */

/* Returns heap memory */
/* ------------------- */
char *exchange_system_string(
		char *exchange_filespecification );

/* Usage */
/* ----- */
LIST *exchange_file_list(
		FILE *appaserver_input_pipe );

/* Usage */
/* ----- */

/* Returns exchange_file_list */
/* -------------------------- */
LIST *exchange_tag_seek_list(
		const char *tag,
		char *stop_tag,
		LIST *exchange_file_list );

/* Usage */
/* ----- */
boolean exchange_open_tag_boolean(
		const char *exchange_ofx_tag,
		LIST *exchange_file_list );

/* Usage */
/* ----- */
boolean exchange_tag_boolean(
		const char *tag,
		char *list_get );

/* Usage */
/* ----- */

/* Returns heap memory or null */
/* --------------------------- */
char *exchange_financial_institution(
		const char *exchange_org_tag,
		LIST *exchange_file_list );

/* Usage */
/* ----- */
double exchange_balance_amount(
		const char *exchange_balamt_tag,
		LIST *exchange_file_list );

typedef struct
{
	LIST *tag_list;
} EXCHANGE_TRANSACTION;

/* Usage */
/* ----- */
LIST *exchange_transaction_list(
		const char *exchange_stmttrn_tag,
		const char *exchange_stmttrn_end_tag,
		LIST *exchange_file_list /* in/out */ );

/* Usage */
/* ----- */
EXCHANGE_TRANSACTION *exchange_transaction_new(
	const char *exchange_stmttrn_tag,
	const char *exchange_stmttrn_end_tag,
	LIST *exchange_file_list );

/* Process */
/* ------- */
EXCHANGE_TRANSACTION *exchange_transaction_calloc(
	void );
