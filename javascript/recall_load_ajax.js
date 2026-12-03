// $APPASERVER_HOME/javascript/recall_load_ajax.js
// ---------------------------------------------------------------
// No warranty and freely available software. Visit appaserver.org
// ---------------------------------------------------------------

class recall_load_ajax {
constructor(
	session_key,
	folder_name,
	primary_key,
	option_array /* Sets [3] */ )
{
	this.submit_url =
		recall_load_ajax_submit_url(
			session_key,
			folder_name,
			primary_key,
			"/recall_server.php" /* destination_server */ );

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
						primary_key,
						false /* not defaultSelected */,
						true /* selected */ );
			}

			Request.open( "DELETE", null );
		}
	}
}
}

function recall_load_ajax_submit_url(
	session_key,
	folder_name,
	primary_key,
	destination_server )
{
	let url =
		destination_server +
		"?" + session_key +
		"&" + folder_name +
		"&" + primary_key;

	return url;
}

