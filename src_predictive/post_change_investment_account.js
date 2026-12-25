// $APPASERVER_HOME/src_predictive/post_change_investment_account.js
// -----------------------------------------------------------------
// No warranty and freely available software. Visit appaserver.org
// -----------------------------------------------------------------
function post_change_investment_account( row )
{
	var element_name;
	var element;
	var element_value;
	let all_done = true;

	if ( row <= 0 )
	{
		post_change_investment_account_each_row();
		// return true; <-- Need to pass through for insert screen.
	}

	// Turn on each edit.
	// ------------------
	element_name = 'certificate_maturity_months_' + row;
	element = document.getElementById( element_name );

	if ( element )
	{
		element.disabled = false;
		all_done = false;
	}

	element_name = 'certificate_maturity_date_' + row;
	element = document.getElementById( element_name );

	if ( element )
	{
		element.disabled = false;
		all_done = false;
	}

	// Return false to break out of loop
	// ---------------------------------
	if ( all_done ) return false;

	// Turn off if not certificate
	// ---------------------------
	element_name = 'investment_medium_' + row;

	element = document.getElementById( element_name );

	if ( element )
	{
		element_value =
			// --------------------------
			// Returns false if not found.
			// --------------------------
			timlib_drop_down_element_value(
				element.options );
	}

	if ( !element || !element_value ) return false;

	if ( element_value != 'certificate' )
	{
		element_name = 'certificate_maturity_months_' + row;
		element = document.getElementById( element_name );
		if ( element ) element.disabled = true;

		element_name = 'certificate_maturity_date_' + row;
		element = document.getElementById( element_name );
		if ( element ) element.disabled = true;
	}

	return true;
}

function post_change_investment_account_each_row()
{
	let row = 1;
	var results;

	while( true )
	{
		results = post_change_investment_account( row );
		if ( results == false ) break;
		row++;
	}

	return true;
}
