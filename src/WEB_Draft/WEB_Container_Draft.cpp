#define DF_Debug

#include "..\..\incl\Broker.h" 
#include "..\..\incl\CardBaseSMJ.h" 
#include "..\..\incl\LOAD.h" 

#include "..\..\incl\WEB\WEB_Main.h"
#include "..\..\incl\WEB\WEB_Server.h"
#include "..\..\incl\WEB\WEB_Utility.h"

#include "..\..\incl\WEB_Draft\WEB_Container_Draft.h"


#include "..\..\incl\WEB_Draft\WEB_Draft_Admin.h"
#include "..\..\incl\WEB_Draft\WEB_Draft_Login.h"
#include "..\..\incl\WEB_Draft\WEB_Draft_Player.h"
#include "..\..\incl\WEB_Draft\WEB_Draft_Leave.h"
#include "..\..\incl\WEB_Draft\WEB_Draft_Public.h"

#include "..\..\incl\WEB_Draft\Draft_Game.h"

#include <Wt/WBootstrapTheme.h> 
#include <Wt/WText.h>
#include <Wt/WFileUpload.h>
#include <Wt/WGridLayout.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WApplication.h>
#include <Wt/WEnvironment.h>
#include <Wt/WTable.h>
#include <Wt/WLineEdit.h>
#include <Wt/WButtonGroup.h>
#include <string>
#include <algorithm>

broker *(WEB_Container_Draft::Bro) = NULL;

WEB_Container_Draft::WEB_Container_Draft(const Wt::WEnvironment& env)
	: WApplication(env)
{
	MISS;
	sParamGameID = sGetParam(env, "gameID");
	sParamAdminID = sGetParam(env, "adminID");
	sParamPlayerID = sGetParam(env, "playerID");

	DG = NULL;	
	
	MISD("#1");
	auto bootstrapTheme = std::make_shared<Wt::WBootstrapTheme>();
	bootstrapTheme->setVersion(Wt::BootstrapVersion::v3);
	bootstrapTheme->setResponsive(true);

	MISD("#2");

	WApplication::instance()->setTheme(bootstrapTheme);
	WApplication::instance()->setTitle("SLR - Draft Maker");
	WApplication::instance()->useStyleSheet(Wt::WLink("./resources/main.css"));
	WApplication::instance()->declareJavaScriptFunction("CopyToClip", 
		"function(text) { navigator.clipboard.writeText(text) }");

	MISD("#3");

	Wt::WColor wTemp;
	wTemp = Wt::WColor(222, 222, 222);
	root()->decorationStyle().setForegroundColor(wTemp);
	wTemp = Wt::WColor(20, 20, 20);
	root()->decorationStyle().setBackgroundColor(wTemp);
	
	MISD("#4");
	Wt::WGridLayout *TempGrid = new Wt::WGridLayout();
	waLink = new Wt::WAnchor();
	waLink->setText("Switch to Replay Analyser");
	waLink->setLink(Wt::WLink(Bro->L->sWebAnalyser));

	GlobaelContainer = root()->addWidget(Wt::cpp14::make_unique<Wt::WContainerWidget>());	
	GlobaelContainer->setLayout(std::unique_ptr<Wt::WGridLayout>(std::move(TempGrid)));

	TempGrid->addWidget(std::unique_ptr<Wt::WWidget>(std::move(waLink)), 1, 0);
	TempGrid->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<h2><b>Draft Maker</b></h2>"))),0,0);
	TempGrid->addWidget(std::unique_ptr<Wt::WWidget>(std::move(tToolbar)),3,0);
	TempGrid->addWidget(std::unique_ptr<Wt::WWidget>(std::move(sToolbar)), 4, 0);	

	MISD("#6");
	
	DLog = new WEB_Draft_Login(this);
	DPub = new WEB_Draft_Public(this);
	DPla = new WEB_Draft_Player(this);
	DAdm = new WEB_Draft_Admin(this);
	DLev = new WEB_Draft_Leave(this);
	
	MISD("#7");
	
	WEB_Toolbar::ToolBarButton(WEB_Toolbar::bToolbar.size(), "Login",  *DLog->cMain, DLog);
	WEB_Toolbar::ToolBarButton(WEB_Toolbar::bToolbar.size(), "Public", *DPub->cMain, DPub);
	WEB_Toolbar::ToolBarButton(WEB_Toolbar::bToolbar.size(), "Player", *DPla->cMain, DPla);
	WEB_Toolbar::ToolBarButton(WEB_Toolbar::bToolbar.size(), "Admin",  *DAdm->cMain, DAdm);
	WEB_Toolbar::ToolBarButton(WEB_Toolbar::bToolbar.size(), "Leave",  *DLev->cMain, DLev);
	

	MISD("#8");

	WEB_Toolbar::bDisable[0] = false;
	WEB_Toolbar::bDisable[1] = true;
	WEB_Toolbar::bDisable[2] = true;
	WEB_Toolbar::bDisable[3] = true;
	WEB_Toolbar::bDisable[4] = true;

	WEB_Toolbar::sToolbar->setCurrentIndex(0);	
	WEB_Toolbar::updateToolbar();

	MISD("#9");
	if(sParamGameID!="")
		DLog->Parameter(sParamGameID, sParamPlayerID, sParamAdminID);
	MISE;
}


WEB_Container_Draft::~WEB_Container_Draft()
{
	MISS;
	MISE;
}

void WEB_Container_Draft::WRefresh()
{
	MISS;
	WEB_Toolbar::updateToolbar();
	MISE;
}

void WEB_Container_Draft::connect()
{
	MISS;	
	if (Bro->W->WW)
		if(Wt::WApplication::instance()->updatesEnabled() == false)
		if (Bro->W->WW->connect
		(this, std::bind(&WEB_Container_Draft::processChatEvent, this, std::placeholders::_1)))
			Wt::WApplication::instance()->enableUpdates(true);	
	MISE;
}

void WEB_Container_Draft::disconnect()
{
	MISS;
	if (Bro->W->WW->disconnect(this))
	{
		MISD("#1");
		Wt::WApplication::instance()->enableUpdates(false);
	}
	MISE;
}

void WEB_Container_Draft::processChatEvent(const MISEvent& event)
{
	MISS;
	MISD(event.Value1_ + ";" + event.Value2_ + ";" + event.Value3_ + ";" + event.Value4_);
	if (DG == NULL)
	{
		MISEA("WTF");
		return;
	}

	if (DG->sGameID != event.Value1_)
	{
		MISEA("wrong game");
		return;
	}

	/*
	if (event.Value2_ == "booster" && WEB_Toolbar::sToolbar->currentIndex() == 1)
	{
		if (Public->WEB_Toolbar::sToolbar->currentIndex() == 0
			&& Bro->vTomeGames[BroGameID]->bTapShowBoosterPerPlayer //nur wen opend boosters
			&& Bro->vTomeGames[BroGameID]->bTapShowPlayer)
			Public->PP->WRefresh();
		if (Public->WEB_Toolbar::sToolbar->currentIndex() == 1
			&& Bro->vTomeGames[BroGameID]->bTapShowBooster)
			Public->PB->WRefresh();
		if (Public->WEB_Toolbar::sToolbar->currentIndex() == 2
			&& Bro->vTomeGames[BroGameID]->bTapShowCards)
			Public->PC->WRefresh();
		if (WEB_Toolbar::sToolbar->currentIndex() == 1)
			Public->WRefresh();
		if (Public->WEB_Toolbar::sToolbar->currentIndex() == 2
			&& Bro->vTomeGames[BroGameID]->bTapShowBoosterPerPlayer)
			Public->PPB->WRefresh();
		}
	if (event.Value2_ == "player")
	{
		if (WEB_Toolbar::sToolbar->currentIndex() == 1
			&& Public->WEB_Toolbar::sToolbar->currentIndex() == 0
			&& Bro->vTomeGames[BroGameID]->bTapShowPlayer)
			Public->PP->WRefresh();
		if (Public->WEB_Toolbar::sToolbar->currentIndex() == 1
			&& Bro->vTomeGames[BroGameID]->bTapShowBooster)
			Public->PB->WRefresh();
		if (WEB_Toolbar::sToolbar->currentIndex() == 1
			&& Public->WEB_Toolbar::sToolbar->currentIndex() == 2
			&& Bro->vTomeGames[BroGameID]->bTapShowCards)
			Public->PC->WRefresh();
		if (WEB_Toolbar::sToolbar->currentIndex() == 1
			&& Public->WEB_Toolbar::sToolbar->currentIndex() == 3
			&& Bro->vTomeGames[BroGameID]->bTapShowBoosterPerPlayer)
			Public->PPB->WRefresh();
		if (WEB_Toolbar::sToolbar->currentIndex() == 1)
			Public->WRefresh();
		if (WEB_Toolbar::sToolbar->currentIndex() == 2)
			//&& getPlayerID() == event.Value3_
			Player->WRefresh();

	}
	if (event.Value2_ == "global")
		switch (WEB_Toolbar::sToolbar->currentIndex())
		{
		case 1: 
			Public->WRefresh();
			switch (Public->WEB_Toolbar::sToolbar->currentIndex())
			{
			case 0: Public->PP->WRefresh();	 break;
			case 1: Public->PB->WRefresh();	 break;
			case 2: Public->PC->WRefresh();	 break;
			case 3: Public->PPB->WRefresh(); break;
			}
			break;
		case 2:
			Player->WRefresh();
			break;
		}

	if (event.Value2_ == "playerScreen" && WEB_Toolbar::sToolbar->currentIndex() == 2)
		if (event.Value3_ == getPlayerID())
			Player->WRefresh();

			*/
	WApplication *app = WApplication::instance();
	app->triggerUpdate();

	MISE;
}

