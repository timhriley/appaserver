/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/library/post_recall.h				*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software: see Appaserver.org	*/
/* -------------------------------------------------------------------- */

#pragma once

#include "boolean.h"
#include "list.h"
#include "session.h"
#include "relation_mto1.h"
#include "folder.h"
#include "query.h"

typedef struct
{
	SESSION_FOLDER *session_folder;
	LIST *folder_attribute_fetch_primary_key_list;
	LIST *relation_mto1_list;
	LIST *relation_mto1_ajax_list;
	RELATION_MTO1 *relation_mto1_ajax;
	FOLDER *one_folder;
	DICTIONARY *dictionary;
	QUERY_DROP_DOWN *query_drop_down;
	char *delimited_string;
	char *return_string;
} POST_RECALL;

/* Usage */
/* ----- */

/* Safely returns */
/* -------------- */
POST_RECALL *post_recall_new(
		char *application_name,
		char *session_key,
		char *login_name,
		char *role_name,
		char *folder_name,
		char *column_name,
		char *primary_data );

/* Process */
/* ------- */
POST_RECALL *post_recall_calloc(
			void );

/* Returns static[256] memory */
/* -------------------------- */
char *post_recall_message(
		char *folder_name,
		char *column_name,
		char *primary_data );

/* Returns component of parameter or null */
/* -------------------------------------- */
char *post_recall_delimited_string(
		LIST *delimited_list );

/* Usage */
/* ----- */

/* Safely returns */
/* -------------- */
DICTIONARY *post_recall_dictionary(
		const char sql_delimiter,
		const char *query_equal,
		char *primary_data,
		LIST *folder_attribute_primary_key_list );

/* Usage */
/* ----- */

/* Returns heap memory or "" */
/* ------------------------- */
char *post_recall_return_string(
		const char attribute_multi_key_delimiter,
		const char widget_drop_down_label_delimiter,
		const char *widget_drop_down_dash_delimiter,
		boolean no_initial_capital_boolean,
		char *post_recall_delimited_string );

