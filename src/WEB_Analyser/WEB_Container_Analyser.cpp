//#define DF_Debug

#include "..\..\incl\Broker.h" 
#include "..\..\incl\LOAD.h"
#include "..\..\incl\WEB\WEB_Main.h"
#include "..\..\incl\WEB\WEB_Server.h"
#include "..\..\incl\WEB\WEB_Utility.h"
#include "..\..\incl\WEB_Analyser\WEB_Analyser.h"
#include "..\..\incl\WEB_Analyser\WEB_CONTAINER_Analyser.h"
#include "..\..\incl\WEB_Analyser\WEB_Event.h"
#include "..\..\incl\WEB_Analyser\WEB_Quest.h"
#include "..\..\incl\WEB_Analyser\WEB_Bounty.h"

#include <Wt/WBootstrapTheme.h> 
#include <Wt/WText.h>
#include <Wt/WFileUpload.h>
#include <Wt/WGridLayout.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WApplication.h>
#include <Wt/WEnvironment.h>
#include <string>


broker *(WEB_Container::Bro) = NULL;

WEB_Container::WEB_Container(const Wt::WEnvironment& env)
	: WApplication(env)
{
	MISS;

	std::string sEvent = sGetParam(env, "EVENT");
	std::string sPARAM = sGetParam(env, "PARAM");

	WA_PARAM = sPARAM;

	if (sPARAM == "DEBUG")
	{
		MISERROR("DEBUG ON");
		WA_Debug = true;
		ReNewTaps();
	}
	if (sPARAM == Bro->L->sAdminKey && Bro->L->sAdminKey != "")
	{
		MISERROR("ADMIN ON");
		MISERROR("DEBUG ON");
		WA_Admin = true;
		WA_Debug = true;
		ReNewTaps();
	}
	
	MISD("#1");
	auto bootstrapTheme = std::make_shared<Wt::WBootstrapTheme>();
	bootstrapTheme->setVersion(Wt::BootstrapVersion::v3);
	bootstrapTheme->setResponsive(true);

	MISD("#2");

	WApplication::instance()->setTheme(bootstrapTheme);
	WApplication::instance()->setTitle("SLR - Replay Analyser");
	WApplication::instance()->useStyleSheet(Wt::WLink("./resources/main.css"));

	MISD("#3");	
	for(unsigned int i = 0; i < EventsMax; i++)Events[i] = new WEB_Event(this, i);

	if (Bro->L->iQuest == 1)Quest = new WEB_Quest(this);
	if (Bro->L->iBounty == 1)Bounty = new WEB_Bounty(this);

	wfuDropZone = new Wt::WFileUpload();
	wtStatus = new Wt::WText("Waiting for Replay");
	
	MISD("#4");
	Wt::WContainerWidget* TempLinkContainer = new Wt::WContainerWidget();
	TempLinkContainer->setMaximumSize(300, 40);
	Wt::WGridLayout* TempLinkGrid = TempLinkContainer->setLayout(Wt::cpp14::make_unique<Wt::WGridLayout>());
	TempLinkGrid->addWidget(Wt::cpp14::make_unique<Wt::WAnchor>(Wt::WLink(Bro->L->sWebAnalyser), "Replay"), 0, 0);
	TempLinkGrid->addWidget(Wt::cpp14::make_unique<Wt::WAnchor>(Wt::WLink(Bro->L->sWebTome), "Tome"), 0, 1);
	TempLinkGrid->addWidget(Wt::cpp14::make_unique<Wt::WAnchor>(Wt::WLink(Bro->L->sWebDraft), "Draft"), 0, 2);

	MISD("#4");
	Wt::WGridLayout *TempGrid = new Wt::WGridLayout();
	GlobaelContainer = root()->addWidget(Wt::cpp14::make_unique<Wt::WContainerWidget>());	
	GlobaelContainer->setLayout(std::unique_ptr<Wt::WGridLayout>(std::move(TempGrid)));
	
	TempGrid->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<h2><b>Replay Analyser</b></h2>"))),0,0);
	TempGrid->addWidget(std::unique_ptr<Wt::WWidget>(std::move(TempLinkContainer)), 1, 0);
	TempGrid->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wfuDropZone)),2,0);
	TempGrid->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtStatus)),3,0);
	TempGrid->addWidget(std::unique_ptr<Wt::WWidget>(std::move(WEB_Toolbar::tToolbar)),4,0);
	TempGrid->addWidget(std::unique_ptr<Wt::WWidget>(std::move(WEB_Toolbar::sToolbar)), 5, 0);

	MISD("#5");

	Wt::WColor wTemp;

	wTemp = Wt::WColor(222, 222, 222);
	root()->decorationStyle().setForegroundColor(wTemp);

	wTemp = Wt::WColor(20, 20, 20);
	root()->decorationStyle().setBackgroundColor(wTemp);

	MISD("#6");	

	for (unsigned int i = 0; i < EventsMax; i++)
		if (Bro->L_getEventRankMode(i) < 10 && i != 20 || sEvent == Bro->L_getEventName(i) || WA_Admin)
			WEB_Toolbar::ToolBarButton(WEB_Toolbar::bToolbar.size(), Bro->L_getEventName(i), *Events[i]->cMain, Events[i]);

	if (Bro->L->iBounty == 1)ToolBarButton(WEB_Toolbar::bToolbar.size(), "Bounty", *Bounty->cMain, Bounty);
	if (Bro->L->iQuest == 1)ToolBarButton(WEB_Toolbar::bToolbar.size(), "Quest", *Quest->cMain, Quest);
	

	ToolBarButton(WEB_Toolbar::bToolbar.size(), "Head", *this->Head->cMain, this->Head);
	ToolBarButton(WEB_Toolbar::bToolbar.size(), "Deck", *this->Deck->cMain, this->Deck);
	ToolBarButton(WEB_Toolbar::bToolbar.size(), "Acti", *this->Acti->cMain, this->Acti);
	
	WEB_Toolbar::sToolbar->setCurrentIndex(WEB_Toolbar::bToolbar.size() -2);	
	if (Bro->L->iBounty == 1)WEB_Toolbar::sToolbar->setCurrentIndex(0);
	if (Bro->L->iQuest == 1)WEB_Toolbar::sToolbar->setCurrentIndex(0);	
	for (unsigned int i = 0; i < EventsMax; i++)
		if (Bro->L_getEventRankMode(i) < 10 && i != 20)WEB_Toolbar::sToolbar->setCurrentIndex(0);

	WEB_Toolbar::updateToolbar();

	MISD("#7");

	wfuDropZone->setFilters(".pmv");

	wfuDropZone->changed().connect([=] 
	{
		MISD("#changed");
		wfuDropZone->upload();
		wtStatus->setText("New File \n");
	});
	wfuDropZone->fileTooLarge().connect([=] 
	{
		MISD("#fileTooLarge");
		wtStatus->setText("File is too large. \n");
	});

	wfuDropZone->uploaded().connect([=] 
	{
		MISD("#uploaded");
		wtStatus->setText("Upload done \n");

		if (NewReplay(WSTRINGtoSTRING(wfuDropZone->spoolFileName())))
		{
			MISD("#NewReplay");
			wtStatus->setText("PMV OK \n");
			Bro->L_ReplayPlus();
		}
		else wtStatus->setText("<h4> An error has occurred </h4> <h4> You may want to contact Ultralord </h4> \n");

		WRefresh();
		WEB_Toolbar::updateFrame();

	});

	MISE;
}


WEB_Container::~WEB_Container()
{
	MISS;
	MISE;
}

void WEB_Container::WRefresh()
{
	MISS;
	MISE;
}

