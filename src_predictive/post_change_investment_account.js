// $APPASERVER_HOME/src_predictive/post_change_investment_account.js
// -----------------------------------------------------------------
// No warranty and freely available software. Visit appaserver.org
// -----------------------------------------------------------------
function post_change_investment_account( row )
{
	var element_name;
	var element;
	var element_value;

	if ( row <= 0 )
	{
		post_change_investment_account_each_row();
		// return true; <-- Need to pass through for insert screen.
	}

	// Turn on each edit.
	// ------------------
	element_name = 'certificate_maturity_months_' + row;
	element = document.getElementById( element_name );

	// All done
	// --------
	if ( !element ) return false;

	element.disabled = false;

	element_name = 'certificate_maturity_date_' + row;
	element = document.getElementById( element_name );

	element.disabled = false;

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
		element.disabled = true;

		element_name = 'certificate_maturity_date_' + row;
		element = document.getElementById( element_name );
		element.disabled = true;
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
