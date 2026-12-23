#define DF_Debug

#include "..\..\incl\Broker.h"
#include "..\..\incl\LOAD.h"
#include "..\..\incl\WEB_Draft\WEB_Draft_Public.h"
#include "..\..\incl\WEB_Draft\WEB_Container_Draft.h"
#include "..\..\incl\WEB_Draft\Draft_Game.h"

#include <Wt/WLink.h>
#include <Wt/WAnchor.h>
#include <Wt/WSlider.h>


broker *(WEB_Draft_Public::Bro) = NULL;

WEB_Draft_Public::WEB_Draft_Public(WEB_Container_Draft*Con_) : Con(Con_)
{
	MISS;
	
	wtGameID = new Wt::WText("");	
	waLink = new Wt::WAnchor();
	waLink->setText("<h5> PublicLink </h5>");

	MISD("#X");
	slider = new Wt::WSlider();
	slider->resize(390, 5);
	slider->disable();	
	sliderText = new Wt::WText("");

	MISD("#A");

	cMain = new Wt::WContainerWidget();	
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtGameID)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(waLink)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(sliderText)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(slider)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));

	MISD("#0");
	
	MISD("#1");

	MISD("#2");

	MISD("#3");
	
	MISD("#2");

	//WRefresh();

	MISE;
}

void WEB_Draft_Public::WRefresh()
{
	MISS;
	unsigned int isBooster = 0;
	unsigned int maxBooster = 0;

	wtGameID->setText("<h4> Game ID: " + Con->DG->sGameID + "</h4>");
	std::stringstream sLink;
	sLink << Bro->L->sWebTome << "?gameID=" << Con->DG->sGameID;
	waLink->setLink(Wt::WLink(sLink.str()));
/*
	for (unsigned int i = 0; i < Bro->vTomeGames[Con->BroGameID]->vPlayer.size(); i++)
	{
		isBooster += Bro->vTomeGames[Con->BroGameID]->vPlayer[i]->iOpendBoostersSum();
		maxBooster += Bro->vTomeGames[Con->BroGameID]->vPlayer[i]->iMaxBoostersSum();
	}
	

	slider->setRange(0, maxBooster);
	slider->setValue(isBooster);
	sliderText->setText(std::to_string(isBooster) + " / " + std::to_string(maxBooster));
	if (Bro->vTomeGames[Con->BroGameID]->bShowGlobalBoosterProgress)
	{
		slider->setHidden(false);
		sliderText->setHidden(false);
	}
	else 
	{
		slider->setHidden(true);
		sliderText->setHidden(true);
	}

	WEB_Toolbar::updateToolbar();
	updateFrame();
	*/
	MISE;
}

