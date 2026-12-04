/* -------------------------------------------------------------------- */
/* $APPASERVER_HOME/library/post_recall.c				*/
/* -------------------------------------------------------------------- */
/* No warranty and freely available software: see Appaserver.org	*/
/* -------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "session.h"
#include "appaserver.h"
#include "appaserver_error.h"
#include "post_recall.h"

POST_RECALL *post_recall_new(
		char *application_name,
		char *session_key,
		char *login_name,
		char *role_name,
		char *folder_name,
		char *primary_data )
{
	POST_RECALL *post_recall;

	if ( !application_name
	||   !session_key
	||   !login_name
	||   !role_name
	||   !folder_name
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

	post_recall->return_string = "Investment [Cash Or Equivalent]";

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

