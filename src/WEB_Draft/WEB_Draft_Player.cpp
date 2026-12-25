#define DF_Debug

#include "..\..\incl\Broker.h"
#include "..\..\incl\Utility.h"
#include "..\..\incl\CardBaseSMJ.h"
#include "..\..\incl\LOAD.h"
#include "..\..\incl\WEB_Draft\WEB_Draft_Player.h"
#include "..\..\incl\WEB_Draft\WEB_Container_Draft.h"
#include "..\..\incl\WEB_Draft\Draft_Game.h"
//#include "..\..\incl\WEB_Tome\WEB_Tome_Leave.h"

//#include "..\..\incl\WEB_Analyser\WEB_Analyser.h"

#include <Wt/WContainerWidget.h>
#include <Wt/WText.h>
#include <Wt/WTable.h>
#include <Wt/WLineEdit.h>
#include <Wt/WVBoxLayout.h>
#include <Wt/WPushButton.h>
#include <Wt/WBreak.h>
#include <Wt/WLink.h>
#include <Wt/WAnchor.h>


broker *(WEB_Draft_Player::Bro) = NULL;

WEB_Draft_Player::WEB_Draft_Player(WEB_Container_Draft *Con_) : Con(Con_)
{
	MISS;

	wtGameID = new Wt::WText("");
	wtPlayerID = new Wt::WText("");
	cMain = new Wt::WContainerWidget();

	wtInfos = new Wt::WTable();
	wtBooster = new Wt::WTable();
	wtCards = new Wt::WTable();
	wtFilter = new Wt::WTable();

	wlFilter = new Wt::WLineEdit();
	wlDeckCode = new Wt::WLineEdit();
	wlDeckCodeReturn = new Wt::WLineEdit();
	
	waLink = new Wt::WAnchor();
	waLink->setText("<h5> Your Player Link </h5>");

	/*
	wfuDropZone = new Wt::WFileUpload();
	wtStatus = new Wt::WText("Waiting for Replay");
	WA = new WEB_Analyser();
	*/

	
	MISD("#0");
	wlFilter->setWidth(Card_Size_X * 7);
	wlDeckCode->setWidth(Card_Size_X * 7);
	wlDeckCodeReturn->setWidth(Card_Size_X * 7);
	
	wtFilter->elementAt(0, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Filter Code"))));
	wtFilter->elementAt(1, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Check Deck Code"))));
	wtFilter->elementAt(2, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Check Result"))));
	wtFilter->elementAt(0, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wlFilter)));
	wtFilter->elementAt(1, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wlDeckCode)));
	wtFilter->elementAt(2, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wlDeckCodeReturn)));

	wtFilter->columnAt(0)->setWidth(Card_Size_X * 2);
	wtFilter->columnAt(1)->setWidth(Card_Size_X * 7);
	wlDeckCodeReturn->disable();
	MISD("#0");

	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtGameID)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtPlayerID)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(waLink)));
	

	//cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wfuDropZone)));
	//cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtStatus)));

	//cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));
	//cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));

	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtInfos)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtBooster)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtCards)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtFilter)));
	//cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtReforge)));
	//cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtHistory)));
	
	MISD("#2");
	/*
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
		if (Con->BroGameID == -1)
		{
			MISEA("WTF !!!");
			return;
		}

		MISD("#uploaded");
		wtStatus->setText("Upload done \n");
		
		if (WA->NewReplay(WSTRINGtoSTRING(wfuDropZone->spoolFileName())))
		{
			switch (WA->TomeAnalyser(new Wt::WTable(), Con->BroGameID))
			{
			case 0: wtStatus->setText("<h3 style='color:Green;'>All OK</h3>");
				break;
			case 1: wtStatus->setText("<h3 style='color:Tomato;'>Error: Could not match Players</h3>");
				break;
			case 2: wtStatus->setText("<h3 style='color:Tomato;'>Error: A not allowed Card was player</h3>");
				break;
			}
		}

	});
	*/
	MISD("#3");

	/*
	wlDeckCode->changed().connect([=]
		{
			std::vector<std::shared_ptr<SMJCard>> Cards = Bro->J->DeckCodeToCardVector(WSTRINGtoSTRING(wlDeckCode->text()));
			std::vector<std::shared_ptr<SMJCard>> CardsError;
			wlDeckCodeReturn->setText(" ");
			
			if (Cards.size() == 0)
			{
				wlDeckCodeReturn->setText("No DeckCode");
				MISD("#ERROR");
				return;
			}

			unsigned int PlayerIndex = Bro->vTomeGames[Con->BroGameID]->iGetPlayerIndex(Con->getPlayerID());
			bool check;

			for (auto C : Cards)
			{
				check = false;
				for (unsigned int i = 0; i < Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters.size() && check==false; i++)
				{
					for (unsigned int ii = 0; ii < Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters[i]->vCards.size() && check == false; ii++)
					{
						if ((
							   Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters[i]->vCards[ii]->reforged == 0
							|| Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters[i]->vCards[ii]->reforged == 2)
							&& Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters[i]->vCards[ii]->cardId == C->cardId)
							check = true;
					}
				}

				if (check == false)CardsError.push_back(C);
			}

			if (CardsError.size() > 0)
			{
				wlDeckCodeReturn->setText("Iligel cards:");
				for (auto C : CardsError)wlDeckCodeReturn->setText(wlDeckCodeReturn->text() + " " + C->cardName );
			}
			else wlDeckCodeReturn->setText("Deck OK");		
			
		});
	*/
	//WRefresh();


	MISE;
}

void WEB_Draft_Player::WRefresh()
{
	MISS;

	if (Con->DG == NULL)
	{
		MISEA("WTF !!!");
		return;
	}

	unsigned int FreeBoosterIndex;
	unsigned int RefrogeIndex;

	wtGameID->setText("<h4> Game ID: " + Con->DG->sGameID + "</h4>");
	wtPlayerID->setText("<h4> Player ID: " + Con->sParamPlayerID + "</h4>");
	std::stringstream sLink;
	sLink << Bro->L->sWebDraft << "?gameID=" + Con->DG->sGameID + "&playerID=" + Con->sParamPlayerID;
	waLink->setLink(Wt::WLink(sLink.str()));

	
	wtCards->clear();
	
	MISD("#1");
	RefreshInfos();
	RefreshBooster();
	
	MISD("#2");

	//wlFilter->setText(Con->BoosterToFilter(Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters, 1));

	MISE;
}



void WEB_Draft_Player::RefreshInfos()
{
	MISS;
	unsigned int iPicksDone = 0;
	unsigned int iToPicks = 0;
	unsigned int iWaitingPicks = 0;
	wtInfos->clear();

	wtInfos->elementAt(0, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Number of picks done"))));
	wtInfos->elementAt(1, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Cards picked from booster"))));
	wtInfos->elementAt(2, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Ready to picks"))));
	wtInfos->elementAt(3, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Waiting for othere player"))));
	wtInfos->elementAt(4, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Total picks"))));
	wtInfos->elementAt(5, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Total Cards"))));

	if (Con->DG->vBoosters.size() == 0 && Con->DG->vPlayer.size() == 0)
	{
		MISEA("No Boosters or Player");
		return;
	}

	for (auto B : Con->DG->vBoosters)
	{
		if (B->NextDraftPullPlayer == atoi(Con->sParamPlayerID.c_str()))iToPicks++;
		else if (B->NextDraftPullPlayer != -1)iWaitingPicks++;
		for (auto C : B->vCards)
			if (C->PlayerID == atoi(Con->sParamPlayerID.c_str()))iPicksDone++;
	}
	wtInfos->elementAt(0, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(iPicksDone / Con->DG->iAmountCardsFromBoosterForPlayer)))));
	wtInfos->elementAt(1, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(iPicksDone)))));
	wtInfos->elementAt(2, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(iToPicks)))));
	wtInfos->elementAt(3, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(iWaitingPicks)))));
	wtInfos->elementAt(4, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(Con->DG->vBoosters.size() / Con->DG->vPlayer.size() * Con->DG->iAmountCardsFromBoosterBeforBurn / Con->DG->iAmountCardsFromBoosterForPlayer)))));
	wtInfos->elementAt(5, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(Con->DG->vBoosters.size() / Con->DG->vPlayer.size() * Con->DG->iAmountCardsFromBoosterBeforBurn)))));

	MISE;
}

void WEB_Draft_Player::RefreshBooster()
{
	MISS;
	unsigned int iCol = 0;
	wtBooster->clear();

	for (auto B : Con->DG->vBoosters)if (B->NextDraftPullPlayer == atoi(Con->sParamPlayerID.c_str()))
	{
		for (auto C : B->vCards)
		{
			//If already pulled by a player the hide
			if (C->PlayerID != -1)
			{
				wtBooster->elementAt(0, iCol)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(
					DrawImg(Bro->J->GetImage(
						0,
						3,
						3,
						Big,
						false),
						Card_Size_X, Card_Size_Y
					))));
				wtBooster->moveColumn(iCol, 0);
			}
			else
			{
				wtBooster->elementAt(0, iCol)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(
					DrawImg(Bro->J->GetImage(
						C->cardId,
						3,
						3,
						Big,
						false),
						Card_Size_X, Card_Size_Y
					))));
				dynamic_cast<Wt::WImage*>(wtBooster->elementAt(0, iCol)->widget(0))->clicked().connect(std::bind( [=]() {
					
					//Return = 0 Local refresh
					//return = 1 last card from booster
					//return = 2 Booster gost to next player
					Con->DG->Pull(B->NextDraftPullPlayer, B, C);
					RefreshBooster();
					}));
			}			
			iCol++;
		}
		break;
	}

	MISE;
}