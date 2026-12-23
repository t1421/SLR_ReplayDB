#define DF_Debug

#include "..\..\incl\Broker.h"
#include "..\..\incl\WEB_Draft\WEB_Draft_Leave.h"
#include "..\..\incl\WEB_Draft\WEB_Container_Draft.h"

#include <Wt/WContainerWidget.h>


broker *(WEB_Draft_Leave::Bro) = NULL;

WEB_Draft_Leave::WEB_Draft_Leave(WEB_Container_Draft *Con_) : Con(Con_)
{
	MISS;

	cMain = new Wt::WContainerWidget();

	MISD("#0");
	//WRefresh();
	MISE;
}

void WEB_Draft_Leave::WRefresh()
{
	MISS;
	
	Con->DG = NULL;
	for(auto B : Con->WEB_Toolbar::bDisable)B = true;
	Con->WEB_Toolbar::bDisable[0] = false;
	Con->WEB_Toolbar::sToolbar->setCurrentIndex(0);
	Con->disconnect();
	Con->WRefresh();

	MISE;
}
