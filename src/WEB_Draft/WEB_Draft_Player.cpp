#define DF_Debug

#include "..\..\incl\Broker.h"
#include "..\..\incl\Utility.h"
#include "..\..\incl\CardBaseSMJ.h"
#include "..\..\incl\LOAD.h"
#include "..\..\incl\WEB_Draft\WEB_Draft_Player.h"
#include "..\..\incl\WEB_Draft\WEB_Container_Draft.h"
#include "..\..\incl\WEB_Draft\Draft_Game.h"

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
	wtRules = new Wt::WText("");

	wtInfos = new Wt::WTable();
	wtBooster = new Wt::WTable();
	wtCards = new Wt::WTable();
	wtFilter = new Wt::WTable();

	wlFilter = new Wt::WLineEdit();
	wlDeckCode = new Wt::WLineEdit();
	wlDeckCodeReturn = new Wt::WLineEdit();
	
	waLink = new Wt::WAnchor();
	waLink->setText("<h5> Your Player Link </h5>");
	
	MISD("#1");

	
	wtFilter->elementAt(0, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Filter Code"))));
	wtFilter->elementAt(1, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Check Deck Code"))));
	wtFilter->elementAt(2, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Check Result"))));
	wtFilter->elementAt(0, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wlFilter)));
	wtFilter->elementAt(1, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wlDeckCode)));
	wtFilter->elementAt(2, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wlDeckCodeReturn)));

	wlDeckCodeReturn->disable();
	MISD("#0");

	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtGameID)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtPlayerID)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(waLink)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<H4> Event Rules </H4>"))));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtRules)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtInfos)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtBooster)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtCards)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WBreak())));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtFilter)));
	
	MISD("#2");

	wlFilter->setWidth(Card_Size_X * 6);
	wlDeckCode->setWidth(Card_Size_X * 6);
	wlDeckCodeReturn->setWidth(Card_Size_X * 6);
	wtFilter->columnAt(0)->setWidth(Card_Size_X * 2);
	wtFilter->columnAt(1)->setWidth(Card_Size_X * 6);

	wlDeckCode->changed().connect([=]
		{
			bool check;
			std::vector<std::shared_ptr<SMJCard>> Cards = Bro->J->DeckCodeToCardVector(WSTRINGtoSTRING(wlDeckCode->text()));
			std::vector<std::shared_ptr<SMJCard>> CardsError;
			wlDeckCodeReturn->setText(" ");
			
			if (Cards.size() == 0)
			{
				wlDeckCodeReturn->setText("No DeckCode");
				MISD("#ERROR");
				return;
			}

			for (auto P : Con->DG->vPlayer)
				if (P->PlayerID == atoi(Con->sParamPlayerID.c_str()))
				{
					for (auto DeckCard : Cards)
					{
						check = false;

						for (unsigned int i = 0; i <P->Deck.size() && check == false; i++)
						{
							if (P->Deck[i]->cardId == DeckCard->cardId)
								check = true;
							
						}

						if (check == false)CardsError.push_back(DeckCard);
					}
					break;
				}

			if (CardsError.size() > 0)
			{
				wlDeckCodeReturn->setText("Iligel cards:");
				for (auto C : CardsError)wlDeckCodeReturn->setText(wlDeckCodeReturn->text() + " " + C->cardName );
			}
			else wlDeckCodeReturn->setText("Deck OK");		
			
		});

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

	wtRules->setText(Con->DG->RuleText());

	MISD("#1");
	RefreshInfos();
	RefreshBooster();
	RefreshCards();
	wlFilter->setText(FilterOfPlayer());
	MISD("#2");	

	MISE;
}



void WEB_Draft_Player::RefreshInfos()
{
	MISS;
	wtInfos->clear();

	wtInfos->elementAt(0, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Picks done"))));
	wtInfos->elementAt(0, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Ready to picks"))));
	wtInfos->elementAt(0, 2)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Waiting for othere Players"))));


	if (Con->DG->vBoosters.size() == 0 && Con->DG->vPlayer.size() == 0)
	{
		MISEA("No Boosters or Player");
		return;
	}
	auto P = Con->DG->getPlayer(atoi(Con->sParamPlayerID.c_str()));

	wtInfos->elementAt(1, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(P->iPicksDone)))));
	wtInfos->elementAt(1, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(P->iToPicks)))));
	wtInfos->elementAt(1, 2)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(P->iWaitingPicks)))));

	wtInfos->columnAt(0)->setWidth(Card_Size_X * 2);
	wtInfos->columnAt(1)->setWidth(Card_Size_X * 4);
	wtInfos->columnAt(2)->setWidth(Card_Size_X * 2);

	wtInfos->elementAt(1, 0)->setContentAlignment( Wt::AlignmentFlag::Left);
	wtInfos->elementAt(1, 1)->setContentAlignment( Wt::AlignmentFlag::Center);
	wtInfos->elementAt(1, 2)->setContentAlignment( Wt::AlignmentFlag::Right);
	wtInfos->elementAt(0, 0)->setContentAlignment( Wt::AlignmentFlag::Left);
	wtInfos->elementAt(0, 1)->setContentAlignment( Wt::AlignmentFlag::Center);
	wtInfos->elementAt(0, 2)->setContentAlignment( Wt::AlignmentFlag::Right);

	BoosterBar *bar = wtInfos->elementAt(2, 0)->addWidget(std::make_unique<BoosterBar>());
	wtInfos->elementAt(2, 0)->setColumnSpan(3);
	bar->setValues(P->iPicksDone,P->iToPicks,P->iWaitingPicks);

	MISE;
}

void WEB_Draft_Player::RefreshBooster()
{
	MISS;
	wtBooster->clear();
	if (!Con->DG->bStartDraft)
	{
		wtBooster->elementAt(0, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<H3> Waiting for Event to Start </H3>"))));
		MISEA("Not Started");
		return;		
	}

	unsigned int iCol = 0;
	bool bRestrictedWait = true;

	auto P = Con->DG->getPlayer(atoi(Con->sParamPlayerID.c_str()));
	if (P->iToPicks > 0)
	{
		for (auto B : Con->DG->vBoosters)
		{
			if (B->NextDraftPullPlayer == P->PlayerID)
			{
				if (Con->DG->bRestrictedMode)
				{
					MISD("XXX1");
					MISD(B->toPick());
					MISD(Con->DG->iRestrictedCounter);
					MISD(Con->DG->iAmountCardsFromBoosterForPlayer);
					if (B->toPick() <= Con->DG->iRestrictedCounter - Con->DG->iAmountCardsFromBoosterForPlayer)continue;
					bRestrictedWait = false;
					MISD("XXX2");
				}
				MISD("XXX3");
				//If already pulled by a player the hide + at the start
				for (auto C : B->vCards)
					if (C->PlayerID != -1)
					{
						wtBooster->elementAt(0, iCol++)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(
							DrawImg(Bro->J->GetImage(
								0,
								3,
								3,
								Big,
								false),
								Card_Size_X, Card_Size_Y
							))));
					}
				MISD("XXX4");
				for (auto C : B->vCards)
					if (C->PlayerID == -1)
					{
						MISD(22);
						wtBooster->elementAt(0, iCol)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(
							DrawImg(Bro->J->GetImage(
								C->cardId,
								3,
								3,
								Big,
								false),
								Card_Size_X, Card_Size_Y
							))));
						MISD(23);
						dynamic_cast<Wt::WImage*>(wtBooster->elementAt(0, iCol)->widget(0))->clicked().connect(std::bind([=]() {

							//Return = 0 Local refresh
							//return = 1 last card from booster
							//return = 2 Booster gost to next player
							//return = 3 Restrigted Number has been decresed
							switch (Con->DG->Pull(B->NextDraftPullPlayer, B, C))
							{
							case 3:
								RefreshBooster();
								Bro->postChatEventMIS(Con->DG->sGameID, "progress", "ALL");
								break;
							case 2:
								RefreshBooster();
								Bro->postChatEventMIS(Con->DG->sGameID, "progress", std::to_string(B->NextDraftPullPlayer));
								break;
							case 0:
								wtBooster->elementAt(0, iCol)->clear();
								wtBooster->elementAt(0, iCol)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(
									DrawImg(Bro->J->GetImage(
										0,
										3,
										3,
										Big,
										false),
										Card_Size_X, Card_Size_Y
									))));
								break;
							case 1:
								RefreshBooster();
								Bro->postChatEventMIS(Con->DG->sGameID, "progress", std::to_string(B->NextDraftPullPlayer));
								break;
							}
							MISD(24);
							RefreshCards();
							FilterOfPlayer();
							RefreshInfos();
							wlFilter->setText(FilterOfPlayer());
							MISD(25);
							}));
						iCol++;
					}
				MISD("XXX5");
				break;
			}
		}
		if (Con->DG->bRestrictedMode && bRestrictedWait)
		{
			wtBooster->elementAt(0, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<H3> Waiting for othere Players to finish there bulk - stand by ... </H3>"))));
		}
	}
	else if (P->iWaitingPicks > 0)
	{
		wtBooster->elementAt(0, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<H3> Waiting for othere Players - stand by ... </H3>"))));		
	}
	else if (P->iWaitingPicks == 0)
	{
		wtBooster->elementAt(0, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<H3> All done - time to build a deck </H3>"))));
	}
	MISD(100);
	wtBooster->rowAt(0)->setHeight(Card_Size_Y);
	MISE;
}

void WEB_Draft_Player::RefreshCards()
{
	MISS;

	unsigned int iRow = 0;
	unsigned int iCol = 0;

	wtCards->clear();

	for(auto P : Con->DG->vPlayer)
		if (P->PlayerID == atoi(Con->sParamPlayerID.c_str()))
		{
			MISD(P->PlayerID);
			MISD(P->Deck.size());
			for (auto C : P->Deck)
			{
				MISD(std::to_string(iRow) + "#" + std::to_string(iCol));
				wtCards->elementAt(iRow, iCol++)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(
					DrawImg(Bro->J->GetImage(
						C->cardId,
						3,
						3,
						Big,
						false),
						Card_Size_X / 3 * 2, Card_Size_Y / 3 * 2
					))));

				if (iCol == 12)
				{
					iCol = 0;
					iRow++;
				}

			}

			break;
		}

	MISE;
}

std::string WEB_Draft_Player::FilterOfPlayer()
{
	MISS;
	std::stringstream ssOUT;
	ssOUT << ",{ ";
	ssOUT << "\"name\":\"" << "MyDraft" << "\",";
	ssOUT << "\"_comment\":\"Your cards for the Draft Event\",";
	ssOUT << "\"text\" : \"ID=0";
	for (auto P : Con->DG->vPlayer)
		if (P->PlayerID == atoi(Con->sParamPlayerID.c_str()))
		{
			for (auto C : P->Deck)ssOUT << "|ID=" << C->cardId;
			break;
		}
	ssOUT << "\"}";
	MISE;
	return ssOUT.str();
}