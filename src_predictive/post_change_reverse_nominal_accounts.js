// $APPASERVER_HOME/src_predictive/post_change_reverse_nominal_accounts.js
// -----------------------------------------------------------------------
// No warranty and freely available software. Visit appaserver.org
// -----------------------------------------------------------------------
function post_change_reverse_nominal_accounts()
{
	var element;
	var value;

	element = timlib_element( "reverse_date" );
	element.disabled = 0;

	element = timlib_element( "undo_yn" );

	// Returns false if not found
	// --------------------------
	value = timlib_drop_down_element_value( element.options );

	if ( value == 'y' )
	{
		element = timlib_element( "reverse_date" );
		element.disabled = 1;
	}

	return true;
}

