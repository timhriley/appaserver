/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/library/post_recall.h				*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software: see Appaserver.org	*/
/* -------------------------------------------------------------------- */

#pragma once

#include "boolean.h"
#include "list.h"
#include "session.h"

typedef struct
{
	SESSION_FOLDER *session_folder;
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
		char *primary_data );

/* Process */
/* ------- */
POST_RECALL *post_recall_calloc(
			void );

