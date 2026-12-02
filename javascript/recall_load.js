// $APPASERVER_HOME/javascript/recall_load.js
// ---------------------------------------------------------------
// No warranty and freely available software. Visit appaserver.org
// ---------------------------------------------------------------

class recall_load {
constructor(
	session_key,
	folder_name,
	cookie_key,
	recall_equal_delimiter /* Probably == */,
	recall_block_delimiter /* Probably ~~ */ )
{
	var element;
	var result;
	let cookie_string = document.cookie;

	if ( !cookie_string.length ) return false;

	this.cookie_load_raw_array =
		cookie_load_raw_array(
			cookie_string,
			';' /* cookie_load_raw_delimiter */ );

	this.cookie_load_raw_key_string =
		cookie_load_raw_key_string(
			cookie_key,
			this.cookie_load_raw_array );

	if ( !this.cookie_load_raw_key_string ) return false;

	this.cookie_load_element_array =
		new cookie_load_element_array(
			recall_equal_delimiter,
			recall_block_delimiter,
			this.cookie_load_raw_key_string );

	for (	const cookie_load_element of
		this.cookie_load_element_array.array )
	{
		element =
			document.getElementById(
				cookie_load_element.name );

		// Ajax elements don't have matching id's
		if ( !element )
		{
			element =
				timlib_name_element(
					cookie_load_element.name );
		}

		/* If the element was removed */
		/* -------------------------- */
		if ( !element ) continue;

		if ( element.type == 'select-one' )
		{
			result =
			recall_load_set_drop_down_element_selected(
				element,
				cookie_load_element.datum_unescape );

			if ( !result
			&&   folder_name.length )
			{
				this.recall_load_ajax =
					new recall_load_ajax(
						session_key,
						folder_name,
						cookie_load_element.
							datum_unescape
							/* primary_key */ );

				if ( this.recall_load_ajax )
				{
					recall_load_set_option(
						element.options
							/* option_array */,
						this.recall_load_ajax.
							ajax_option );
				}
			}
		}
		else
		if ( element.type == 'checkbox' )
		{
			recall_load_set_checkbox_element(
				element,
				cookie_load_element.datum_unescape );
		}
		else
		{
	     		element.value = cookie_load_element.datum_unescape;
		}
	}
}
}

function recall_load_set_drop_down_element_selected(
	element,
	datum_unescape )
{
	for ( const option of element.options )
	{
		if ( option.value == datum_unescape )
		{
			option.selected = true;
			return true;
		}
	}

	return false;
}

function recall_load_set_checkbox_element(
	element,
	datum_unescape )
{
	if ( datum_unescape == 'Y' ) element.checked = true;

	return true;
}


function recall_load_upload_copy(
	element,
	recall_widget_name )
{
	var recall_element;
	var basename_array;

	recall_element = document.getElementById( recall_widget_name );

	if ( !recall_element )
	{
		alert( 'ERROR: getElementById() failed' );
		return false;
	}

	// Element.value is a DOS filespecification, so isolate the basename.
	basename_array = element.value.split( '\\' );
	recall_element.value = basename_array[ basename_array.length - 1 ];

	return true;
}

function recall_load_set_option(
	option_array,
	ajax_option )
{
	// Skip select, is_empty, not_empty
	option_array[ 3 ] = ajax_option;
}

class recall_load_ajax{
constructor(
	session_key,
	folder_name,
	primary_key )
{
	this.ajax_option =
		new Option(
			"Investment [Cash Or Equivalent]",
			"investment",
			false /* defaultSelected */,
			true /* selected */ );
}
}
