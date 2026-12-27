#define DF_Debug

#include "..\..\incl\Broker.h"
#include "..\..\incl\LOAD.h"
#include "..\..\incl\WEB_Draft\WEB_Draft_Public.h"
#include "..\..\incl\WEB_Draft\WEB_Container_Draft.h"
#include "..\..\incl\WEB_Draft\Draft_Game.h"

#include <Wt/WLink.h>
#include <Wt/WAnchor.h>
#include <Wt/WTable.h>

broker *(WEB_Draft_Public::Bro) = NULL;

WEB_Draft_Public::WEB_Draft_Public(WEB_Container_Draft*Con_) : Con(Con_)
{
	MISS;
	
	wtGameID = new Wt::WText("");	
	waLink = new Wt::WAnchor();
	waLink->setText("<h5> PublicLink </h5>");

	wtRules = new Wt::WText("");

	MISD("#X");
	wtInfos = new Wt::WTable();
	wtTabelle = new Wt::WTable();

	MISD("#A");

	cMain = new Wt::WContainerWidget();	
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtGameID)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(waLink)));	
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<H4> Event Rules </H4>"))));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtRules)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtInfos)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtTabelle)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));

	MISD("#0");
	wtInfos->elementAt(0, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Total Picks done"))));
	wtInfos->elementAt(0, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Total Ready to picks"))));
	wtInfos->elementAt(0, 2)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Total Waiting for othere Players"))));
	
	wtInfos->columnAt(0)->setWidth(Card_Size_X * 2);
	wtInfos->columnAt(1)->setWidth(Card_Size_X * 4);
	wtInfos->columnAt(2)->setWidth(Card_Size_X * 2);

	wtInfos->elementAt(1, 0)->setContentAlignment(Wt::AlignmentFlag::Left);
	wtInfos->elementAt(1, 1)->setContentAlignment(Wt::AlignmentFlag::Center);
	wtInfos->elementAt(1, 2)->setContentAlignment(Wt::AlignmentFlag::Right);
	wtInfos->elementAt(0, 0)->setContentAlignment(Wt::AlignmentFlag::Left);
	wtInfos->elementAt(0, 1)->setContentAlignment(Wt::AlignmentFlag::Center);
	wtInfos->elementAt(0, 2)->setContentAlignment(Wt::AlignmentFlag::Right);

	TotalBar = wtInfos->elementAt(2, 0)->addWidget(std::make_unique<BoosterBar>());
	wtInfos->elementAt(2, 0)->setColumnSpan(3);
	
	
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
	sLink << Bro->L->sWebDraft << "?gameID=" << Con->DG->sGameID;
	waLink->setLink(Wt::WLink(sLink.str()));

	wtRules->setText(Con->DG->RuleText());

	unsigned int iPicksDone = 0;
	unsigned int iToPicks = 0;
	unsigned int iWaitingPicks = 0;
	unsigned int iRow = 0;
	BoosterBar* TempBar;

	wtTabelle->clear();
	wtTabelle->elementAt(iRow, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Player"))));
	wtTabelle->elementAt(iRow, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("done"))));
	wtTabelle->elementAt(iRow, 2)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("to picks"))));
	wtTabelle->elementAt(iRow, 3)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Waiting"))));
	wtTabelle->columnAt(0)->setWidth(Card_Size_X * 3);
	wtTabelle->columnAt(1)->setWidth(Card_Size_X * 2);
	wtTabelle->columnAt(2)->setWidth(Card_Size_X * 1);
	wtTabelle->columnAt(3)->setWidth(Card_Size_X * 2);
	
	wtTabelle->elementAt(iRow, 1)->setContentAlignment(Wt::AlignmentFlag::Left);
	wtTabelle->elementAt(iRow, 2)->setContentAlignment(Wt::AlignmentFlag::Center);
	wtTabelle->elementAt(iRow, 3)->setContentAlignment(Wt::AlignmentFlag::Right);

	for (auto P : Con->DG->vPlayer)
	{
		iRow++;
		wtTabelle->elementAt(iRow, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(P->Name))));
		wtTabelle->elementAt(iRow, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(P->iPicksDone)))));
		wtTabelle->elementAt(iRow, 2)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(P->iToPicks)))));
		wtTabelle->elementAt(iRow, 3)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(P->iWaitingPicks)))));
		wtTabelle->elementAt(iRow, 1)->setContentAlignment(Wt::AlignmentFlag::Left);
		wtTabelle->elementAt(iRow, 2)->setContentAlignment(Wt::AlignmentFlag::Center);
		wtTabelle->elementAt(iRow, 3)->setContentAlignment(Wt::AlignmentFlag::Right);

		TempBar = wtTabelle->elementAt(++iRow, 1)->addWidget(std::make_unique<BoosterBar>());
		wtTabelle->elementAt(iRow, 1)->setColumnSpan(3);
		TempBar->setValues(P->iPicksDone, P->iToPicks, P->iWaitingPicks);
		iPicksDone += P->iPicksDone;
		iToPicks += P->iToPicks;
		iWaitingPicks += P->iWaitingPicks;
	}
	wtInfos->elementAt(1, 0)->clear();
	wtInfos->elementAt(1, 1)->clear();
	wtInfos->elementAt(1, 2)->clear();

	wtInfos->elementAt(1, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(iPicksDone)))));
	wtInfos->elementAt(1, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(iToPicks)))));
	wtInfos->elementAt(1, 2)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(iWaitingPicks)))));

	TotalBar->setValues(iPicksDone, iToPicks, iWaitingPicks);
	
	MISE;
}

