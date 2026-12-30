/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/src_predictive/feeder_row_exist.h			*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software. Visit appaserver.org	*/
/* -------------------------------------------------------------------- */

#pragma once

#include "list.h"
#include "boolean.h"

#define FEEDER_ROW_EXIST_SELECT		"feeder_date,"			\
					"file_row_description,"		\
					"transaction_date_time,"	\
					"file_row_amount,"		\
					"file_row_balance"

typedef struct
{
	char *feeder_date;
	char *file_row_description;
	char *transaction_date_time;
	double file_row_amount;
	double file_row_balance;
} FEEDER_ROW_EXIST;

/* Usage */
/* ----- */
LIST *feeder_row_exist_list(
		const char *feeder_row_table,
		char *feeder_account_name,
		char *feeder_match_minimum_date );

/* Process */
/* ------- */

/* Returns static[128] memory */
/* -------------------------- */
char *feeder_row_exist_where(
		char *feeder_account_name,
		char *feeder_match_minimum_date );

/* Returns heap memory */
/* ------------------- */
char *feeder_row_exist_system_string(
		const char *feeder_row_exist_select,
		const char *feeder_row_table,
		char *feeder_row_exist_where );

FEEDER_ROW_EXIST *feeder_row_exist_parse(
		char *input );

FEEDER_ROW_EXIST *feeder_row_exist_calloc(
		void );

/* Usage */
/* ----- */
FEEDER_ROW_EXIST *feeder_row_exist_seek(
		char *international_date,
		char *description_embedded,
		LIST *feeder_row_exist_list );

/* Usage */
/* ----- */
double feeder_row_exist_sum(
		LIST *feeder_row_list );

