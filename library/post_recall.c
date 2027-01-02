/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/library/post_recall.c				*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software: see Appaserver.org	*/
/* -------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "session.h"
#include "sql.h"
#include "appaserver.h"
#include "attribute.h"
#include "widget.h"
#include "attribute.h"
#include "appaserver_error.h"
#include "post_recall.h"

POST_RECALL *post_recall_new(
		char *application_name,
		char *session_key,
		char *login_name,
		char *role_name,
		char *folder_name,
		char *column_name,
		char *primary_data )
{
	POST_RECALL *post_recall;

	if ( !application_name
	||   !session_key
	||   !login_name
	||   !role_name
	||   !folder_name
	||   !column_name
	||   !primary_data )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: parameter is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	post_recall = post_recall_calloc();

	post_recall->session_folder =
		/* --------------------------------------------- */
		/* Each parameter is security inspected.	 */
		/* Any error will exit(1).			 */
		/* --------------------------------------------- */
		session_folder_integrity_exit(
			0 /* argc */,
			(char **)0 /* argv */,
			application_name,
			session_key,
			login_name,
			role_name,
			folder_name,
			APPASERVER_LOOKUP_STATE /* state1 */,
			APPASERVER_UPDATE_STATE /* state2 */ );

	appaserver_error_message_file(
		application_name,
		login_name,
		/* -------------------------- */
		/* Returns static[256] memory */
		/* -------------------------- */
		post_recall_message(
			folder_name,
			column_name,
			primary_data ) );

	post_recall->folder_attribute_fetch_primary_key_list =
		folder_attribute_fetch_primary_key_list(
			folder_name );

	post_recall->relation_mto1_list =
		relation_mto1_list(
			folder_name,
			post_recall->
				folder_attribute_fetch_primary_key_list );

	post_recall->relation_mto1_ajax_list =
		relation_mto1_ajax_list(
			post_recall->relation_mto1_list );

	post_recall->relation_mto1_ajax =
		relation_mto1_related_attribute_seek(
			column_name /* related_attribute_name */,
			post_recall->relation_mto1_ajax_list );

	if ( !post_recall->relation_mto1_ajax )
	{
		post_recall->relation_mto1_ajax =
			relation_mto1_related_attribute_seek(
				"null" /* related_attribute_name */,
				post_recall->relation_mto1_ajax_list );
	}

	if ( !post_recall->relation_mto1_ajax )
	{
		post_recall->return_string =
			/* ------------------------- */
			/* Returns heap memory or "" */
			/* ------------------------- */
			post_recall_return_string(
				ATTRIBUTE_MULTI_KEY_DELIMITER,
				WIDGET_DROP_DOWN_LABEL_DELIMITER,
				WIDGET_DROP_DOWN_DASH_DELIMITER,
				0 /* not no_initial_capital */,
				(char *)0 /* post_recall_delimited_string */ );

		return post_recall;
	}

	post_recall->one_folder =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		folder_fetch(
			post_recall->relation_mto1_ajax->one_folder_name,
			(LIST *)0 /* role_attribute_exclude_lookup_name_list */,
			/* Sets folder_attribute_primary_list */
			/* Sets folder_attribute_primary_key_list */
			/* Sets folder_attribute_name_list */
			1 /* fetch_folder_attribute_list */,
			0 /* not fetch_attribute */,
			0 /* not cache_boolean */ );

	post_recall->dictionary =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		post_recall_dictionary(
			SQL_DELIMITER,
			QUERY_EQUAL,
			primary_data,
			post_recall->
				one_folder->
				folder_attribute_primary_key_list );

	post_recall->query_drop_down =
		/* -------------- */
		/* Safely returns */
		/* -------------- */
		query_drop_down_new(
			application_name,
			(char *)0 /* session_key */,
			login_name,
			(char *)0 /* role_name */,
			(char *)0 /* state */,
			post_recall->one_folder->folder_name
				/* many_folder_name */,
			(char *)0
				/* one_folder_name */,
			(char *)0 /* related_column */,
			post_recall->one_folder->folder_attribute_list
				/* one_folder_attribute_list */,
			post_recall->
				one_folder->
				populate_drop_down_process_name,
			(LIST *)0 /* relation_mto1_list */,
			post_recall->dictionary
				/* drop_down_dictionary */,
			(SECURITY_ENTITY *)0,
			(LIST *)0 /* common_name_list */ );

	post_recall->delimited_string =
		/* -------------------------------------- */
		/* Returns component of parameter or null */
		/* -------------------------------------- */
		post_recall_delimited_string(
			post_recall->query_drop_down->delimited_list );

	post_recall->return_string =
		/* ------------------------- */
		/* Returns heap memory or "" */
		/* ------------------------- */
		post_recall_return_string(
			ATTRIBUTE_MULTI_KEY_DELIMITER,
			WIDGET_DROP_DOWN_LABEL_DELIMITER,
			WIDGET_DROP_DOWN_DASH_DELIMITER,
			post_recall->one_folder->no_initial_capital,
			post_recall->delimited_string );

	return post_recall;
}

POST_RECALL *post_recall_calloc( void )
{
	POST_RECALL *post_recall;

	if ( ! ( post_recall = calloc( 1, sizeof ( POST_RECALL ) ) ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: calloc() returned empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	return post_recall;
}

char *post_recall_delimited_string( LIST *delimited_list )
{
	if ( list_length( delimited_list ) > 1 )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: list_length(%s) > 1\n",
			__FILE__,
			__FUNCTION__,
			__LINE__,
			list_display( delimited_list ) );
		exit( 1 );
	}

	if ( !list_length( delimited_list ) ) return NULL;

	return list_first( delimited_list );
}

char *post_recall_return_string(
		const char attribute_multi_key_delimiter,
		const char widget_drop_down_label_delimiter,
		const char *widget_drop_down_dash_delimiter,
		boolean no_initial_capital,
		char *delimited_string )
{
	char *return_string;

	if ( !delimited_string ) return "";

	return_string =
		/* ------------------- */
		/* Returns heap memory */
		/* ------------------- */
		widget_drop_down_option_display_string(
			widget_drop_down_label_delimiter,
			widget_drop_down_dash_delimiter,
			no_initial_capital,
			/* ------------------------ */
			/* Returns static[2] memory */
			/* ------------------------ */
			sql_delimiter_string(
				attribute_multi_key_delimiter ),
			delimited_string /* container_value */ );

	return return_string;
}

DICTIONARY *post_recall_dictionary(
		const char sql_delimiter,
		const char *query_equal,
		char *primary_data,
		LIST *primary_key_list )
{
	LIST *data_list;

	if ( !primary_data
	||   !list_length( primary_key_list ) )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: parameter is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	data_list =
		attribute_data_list(
			sql_delimiter,
			primary_data
				/* data_list_string */ );

	if ( list_length( data_list ) != list_length( primary_key_list ) )
	{
		char message[ 1024 ];

		snprintf(
			message,
			sizeof ( message ),
			"list_length(%s) != list_length(%s)",
			list_display( data_list ),
			list_display( primary_key_list ) );

		appaserver_error_stderr_exit(
			__FILE__,
			__FUNCTION__,
			__LINE__,
			message );
	}

	return
	/* -------------------------- */
	/* Returns dictionary_small() */
	/* -------------------------- */
	attribute_query_dictionary(
		/* -------------------------------------------------- */
		/* Drop-downs don't have this entry in the dictionary */
		/* -------------------------------------------------- */
		(char *)0 /* query_relation_operator_prefix */,
		query_equal,
		primary_key_list,
		data_list );
}

char *post_recall_message(
		char *folder_name,
		char *column_name,
		char *primary_data )
{
	static char message[ 256 ];

	if ( !folder_name
	||   !column_name
	||   !primary_data )
	{
		fprintf(stderr,
			"ERROR in %s/%s()/%d: parameter is empty.\n",
			__FILE__,
			__FUNCTION__,
			__LINE__ );
		exit( 1 );
	}

	snprintf(
		message,
		sizeof ( message ),
		"post_recall %s %s %s",
		folder_name,
		column_name,
		primary_data );

	return message;
}

