//#define DF_Debug

#include "..\..\incl\Broker.h"
#include "..\..\incl\WEB_Tome\WEB_Tome_Leave.h"
#include "..\..\incl\WEB_Tome\WEB_Container_Tome.h"

#include <Wt/WContainerWidget.h>


broker *(WEB_Tome_Leave::Bro) = NULL;

WEB_Tome_Leave::WEB_Tome_Leave(WEB_Container_Tome *Con_) : Con(Con_)
{
	MISS;

	cMain = new Wt::WContainerWidget();

	MISD("#0");
	//WRefresh();
	MISE;
}

void WEB_Tome_Leave::WRefresh()
{
	MISS;
	
	Con->BroGameID = -1;
	for(auto B : Con->WEB_Toolbar::bDisable)B = true;
	Con->WEB_Toolbar::bDisable[0] = false;
	Con->WEB_Toolbar::sToolbar->setCurrentIndex(0);
	Con->disconnect();
	Con->WRefresh();

	MISE;
}
