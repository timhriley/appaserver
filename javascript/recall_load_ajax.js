// $APPASERVER_HOME/javascript/recall_load_ajax.js
// ---------------------------------------------------------------
// No warranty and freely available software. Visit appaserver.org
// ---------------------------------------------------------------

class recall_load_ajax {
constructor(
	application_name,
	session_key,
	login_name,
	role_name,
	folder_name,
	column_name,
	primary_data,
	option_array /* Sets [3] */ )
{
	this.submit_url =
		recall_load_ajax_submit_url(
			application_name,
			session_key,
			login_name,
			role_name,
			folder_name,
			column_name,
			primary_data,
			"post_recall" /* destination_server */ );

console.log( this.submit_url );

	// Use a local variable.
	// This doesn't work if the class variable is used.
	let Request = new XMLHttpRequest();
	this.XMLHttpRequest = Request;

	Request.open(
		"GET" /* RequestMethod */,
		this.submit_url,
		true /* AsynchronousBoolean */ );

	Request.send( null );

	Request.onreadystatechange = function()
	{
		if ( Request.readyState == 4 )
		{
			if ( Request.responseText.length )
			{
				// Skip select, is_empty, and not_empty
				option_array[ 3 ] =
					new Option(
						Request.responseText,
						primary_data,
						false /* not defaultSelected */,
						true /* selected */ );
			}

			Request.open( "DELETE", null );
		}
	}
}
}

function recall_load_ajax_submit_url(
	application_name,
	session_key,
	login_name,
	role_name,
	folder_name,
	column_name,
	primary_data,
	destination_server )
{
	let url =
		destination_server +
		'?' + application_name +
		'&' + session_key +
		'&' + login_name +
		'&' + role_name +
		'&' + folder_name +
		'&' + column_name +
		'&' + primary_data;

	return url;
}

