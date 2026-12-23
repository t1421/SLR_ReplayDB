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
	/*
	wtBooster = new Wt::WTable();
	wtReforge = new Wt::WTable();
	wtHistory = new Wt::WTable();
	wtFilter = new Wt::WTable();
	wbReforge = new Wt::WPushButton("Reforge");	
	wlDeckCode = new Wt::WLineEdit();
	wlDeckCodeReturn = new Wt::WLineEdit();
	wlFilter = new Wt::WLineEdit();
	waLink = new Wt::WAnchor();
	waLink->setText("<h5> Your Player Link </h5>");
	*/
	/*
	wfuDropZone = new Wt::WFileUpload();
	wtStatus = new Wt::WText("Waiting for Replay");
	WA = new WEB_Analyser();
	*/

	/*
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

	
	wbReforge->setWidth(Card_Size_X);
	wbReforge->setHeight(Card_Size_Y);
	
	wtReforge->elementAt(0, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(DrawImg("./resources/Boosters/-91.png",Card_Size_X, Card_Size_Y))));	
	wtReforge->elementAt(0, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(DrawImg(Bro->J->GetImage(0, 3, 3, Big,  false), Card_Size_X, Card_Size_Y))));
	wtReforge->elementAt(0, 2)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(DrawImg(Bro->J->GetImage(0, 3, 3, Big, false), Card_Size_X, Card_Size_Y))));
	wtReforge->elementAt(0, 3)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(DrawImg(Bro->J->GetImage(0, 3, 3, Big, false), Card_Size_X, Card_Size_Y))));
	wtReforge->elementAt(0, 4)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(DrawImg(Bro->J->GetImage(0, 3, 3, Big, false), Card_Size_X, Card_Size_Y))));
	wtReforge->elementAt(0, 5)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wbReforge)));
	wtReforge->elementAt(0, 6)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(DrawImg(Bro->J->GetImage(0, 3, 3, Big, false), Card_Size_X, Card_Size_Y))));
	
	MISD("#1");

	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtGameID)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtPlayerID)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(waLink)));
	

	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wfuDropZone)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtStatus)));

	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));

	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtBooster)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtFilter)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtReforge)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtHistory)));
	
	MISD("#2");
	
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

	MISD("#3");

	wbReforge->clicked().connect(std::bind([=]() {
		unsigned int PlayerIndex = Bro->vTomeGames[Con->BroGameID]->iGetPlayerIndex(Con->getPlayerID());
		MISD("#0");
		MISD(Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->ReforgeBooster->vCards.size());
		Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->ReforgeBooster->vCards[4] =
		Bro->J->Reforge(Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->ReforgeBooster);
		MISD("#1");
		Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters.push_back(new Tome_Booster("-91"));
		Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters[Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters.size() - 1]->iLfdnr = Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters.size() - 1;
			//Bro->vTomeGames[Con->BroGameID]->AllBoosters();
		MISD("#2");
		for (unsigned int i = 0; i < 5; i++)
		{
			if (i < 4)Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->ReforgeBooster->vCards[i]->reforged = 1;
			Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters[Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters.size() - 1]->vCards.push_back(
				std::make_unique<SMJCard>(*(Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->ReforgeBooster->vCards[i])));

			MISD(Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters[Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters.size() - 1]->vCards[i]->reforged);
			if (i < 4)Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->ReforgeBooster->vCards[i] = std::make_unique<SMJCard>(0);
		}
		MISD("#3");
		Bro->vTomeGames[Con->BroGameID]->bSaveGame();
		Bro->postChatEventMIS(std::to_string(Con->BroGameID), "global");
		}));
	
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
	
	//WRefresh();
	*/

	MISE;
}

void WEB_Draft_Player::WRefresh()
{
	MISS;
	/*
	std::string playerID = Con->getPlayerID();
	int PlayerIndex = Bro->vTomeGames[Con->BroGameID]->iGetPlayerIndex(playerID);
	MISD(playerID);
	MISD(PlayerIndex);
	if (PlayerIndex < 0)
	{
		MISEA("V2 !!!");
		Con->Leave->WRefresh();
		return;
	}

	unsigned int FreeBoosterIndex;
	unsigned int RefrogeIndex;

	wtGameID->setText("<h4> Game ID: " + Bro->vTomeGames[Con->BroGameID]->sGameID + "</h4>");
	wtPlayerID->setText("<h4> Player ID: " + playerID + "</h4>");
	std::stringstream sLink;
	sLink << Bro->L->sWebTome << "?gameID=" + Bro->vTomeGames[Con->BroGameID]->sGameID + "&playerID=" + playerID;
	waLink->setLink(Wt::WLink(sLink.str()));

	std::vector<std::pair<std::string, std::string>> EnumBoosters = Bro->J->EnumBoosters;
	for (unsigned int i = 0; i < EnumBoosters.size(); i++)if (EnumBoosters[i].first == "-3")FreeBoosterIndex = i;
	for (unsigned int i = 0; i < EnumBoosters.size(); i++)if (EnumBoosters[i].first == "-91")RefrogeIndex = i;

	wtBooster->clear();
	wtHistory->clear();
	MISD("#0");
	Con->DrawBooster(wtHistory, Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters, 1);
	MISD("#1");
	wtBooster->elementAt(1, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Opened"))));
	wtBooster->elementAt(2, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Total"))));
	
	
	for (unsigned int i = 0; i < EnumBoosters.size(); i++)
	{
		wtBooster->elementAt(0, i + 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(
			DrawImg(Bro->L->sBOOSTER_PATH + EnumBoosters[i].first + ".png", Booster_Size_X, Booster_Size_Y)
		)));
		wtBooster->elementAt(1, i + 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->iOpenBoosterOfType(EnumBoosters[i].first))))));
		wtBooster->elementAt(2, i + 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->iMaxBoosters[i])))));
		wtBooster->elementAt(3, i + 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WPushButton("Open"))));
		wtBooster->elementAt(3, i + 1)->widget(0)->setWidth(Booster_Size_X);

		if (Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->iOpenBoosterOfType(EnumBoosters[i].first)
			+ Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->iOpenBoosterOfType(EnumBoosters[FreeBoosterIndex].first)
			>= Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->iMaxBoosters[i]
			+ Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->iMaxBoosters[FreeBoosterIndex]
			//|| i == FreeBoosterIndex
			|| Bro->vTomeGames[Con->BroGameID]->bAllowOpening == false
			)wtBooster->elementAt(3, i + 1)->widget(0)->disable();

		dynamic_cast<Wt::WPushButton *>(wtBooster->elementAt(3, i + 1)->widget(0))->clicked().connect(std::bind([=]() {
			//Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters.push_back(Bro->J_OpenBooster(EnumBoosters[i].first));
			Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters.push_back(Bro->J->OpenBooster(EnumBoosters[i].first,
				Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters, Bro->vTomeGames[Con->BroGameID]));

			if (Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->iMaxBoosters[i] < Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->iOpenBoosterOfType(EnumBoosters[i].first))
				Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters[Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters.size() - 1]->sType = "-3";
			Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters[Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters.size() - 1]->iLfdnr =
				Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters.size() - 1;
				//Bro->vTomeGames[Con->BroGameID]->AllBoosters();
						
			Bro->vTomeGames[Con->BroGameID]->bSaveGame();
			WRefresh();
			Bro->postChatEventMIS(std::to_string(Con->BroGameID), "booster");
		}));		

		wtBooster->elementAt(0, i + 1)->setContentAlignment(Wt::AlignmentFlag::Center | Wt::AlignmentFlag::Middle);
		wtBooster->elementAt(1, i + 1)->setContentAlignment(Wt::AlignmentFlag::Center | Wt::AlignmentFlag::Middle);
		wtBooster->elementAt(2, i + 1)->setContentAlignment(Wt::AlignmentFlag::Center | Wt::AlignmentFlag::Middle);
		wtBooster->elementAt(3, i + 1)->setContentAlignment(Wt::AlignmentFlag::Center | Wt::AlignmentFlag::Middle);

		if (i == FreeBoosterIndex || i == RefrogeIndex)
		{			
			wtBooster->elementAt(3, i + 1)->removeWidget(wtBooster->elementAt(3, i + 1)->widget(0)); 
			wtBooster->moveColumn(i + 1, 1);	
		}
		
	}
	MISD("#2");


	for(unsigned int i = 0 ; i < wtBooster->columnCount() ; i++)
	wtBooster->columnAt(i)->setWidth(Card_Size_X * 9 / wtBooster->columnCount());

	wlFilter->setText(Con->BoosterToFilter(Bro->vTomeGames[Con->BroGameID]->vPlayer[PlayerIndex]->vBoosters, 1));
	
	//wtReforge->clear();
	if (Bro->vTomeGames[Con->BroGameID]->bAllowRefroging)
	{
		wtReforge->setHidden(false);
		UpdateReforgeBoosterTabelle();
		UpdateReforgeOverview();
	}
	else wtReforge->setHidden(true);

	//Bro->postChatEventMIS(std::to_string(Con->BroGameID), "booster");
	*/
	MISE;
}

