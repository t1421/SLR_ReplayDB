#define DF_Debug


//Disabel all options wenn event gestartet


#include "..\..\incl\Broker.h"
#include "..\..\incl\Replay.h" 
#include "..\..\incl\CardBaseSMJ.h"
#include "..\..\incl\LOAD.h"

#include "..\..\incl\WEB_Draft\WEB_Draft_Admin.h"
#include "..\..\incl\WEB_Draft\WEB_Container_Draft.h"
#include "..\..\incl\WEB_Draft\Draft_Game.h"

//#include "..\..\incl\WEB_Analyser\WEB_Analyser.h"

#include <Wt/WContainerWidget.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>
#include <Wt/WGridLayout.h>
#include <Wt/WCheckBox.h>
#include <Wt/WPushButton.h>
#include <Wt/WLineEdit.h>
#include <Wt/WBreak.h>
#include <Wt/WLength.h>
#include <Wt/WLink.h>
#include <Wt/WAnchor.h>
#include <Wt/WRadioButton.h>
#include <Wt/WComboBox.h>


broker *(WEB_Draft_Admin::Bro) = NULL;


struct Draft_Player_Struct
{
	Wt::WText* wtPlayerID;
	Wt::WLineEdit* wlPlayerName;
	Wt::WPushButton* wbDel;
	Wt::WPushButton* wbMes;
	Wt::WAnchor* waLink;
	Wt::WTableRow* wrRow;


	Draft_Player_Struct(Player* Player)
	{
		wrRow = new Wt::WTableRow();
		wtPlayerID = new Wt::WText(std::to_string(Player->PlayerID));
		wlPlayerName = new Wt::WLineEdit(Player->Name);
		wbDel = new Wt::WPushButton("Del");
		wbMes = new Wt::WPushButton("Mes");
		waLink = new Wt::WAnchor();
		waLink->setText("Link");
	};
	void FILL()
	{
		wrRow->elementAt(0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtPlayerID)));
		wrRow->elementAt(1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wlPlayerName)));
		wrRow->elementAt(2)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wbDel)));
		wrRow->elementAt(3)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wbMes)));
		wrRow->elementAt(4)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(waLink)));
	};
};

struct Draft_BoosterSettings_Struct
{
	std::string sID;
	std::string sImgPath;
	Wt::WLineEdit* wlAmount;	
	Wt::WTableColumn* wrColumn;


	Draft_BoosterSettings_Struct(Wt::WTableColumn *_wrColumn, std::string _sID, std::string _sAmount, std::string _sImgPath)
	{
		wrColumn = _wrColumn;
		sID = _sID;
		wlAmount = new Wt::WLineEdit(_sAmount);
		sImgPath = _sImgPath;

		wrColumn->elementAt(0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(DrawImg(sImgPath + sID + ".png", Booster_Size_X, Booster_Size_Y))));
		wrColumn->elementAt(1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wlAmount)));
	};
};


WEB_Draft_Admin::WEB_Draft_Admin(WEB_Container_Draft *Con_) : Con(Con_)
{
	MISS;
	/*
	auto bindCheckBox = [=](Wt::WCheckBox* cb, bool Draft_Game::* member) {
		cb->clicked().connect([=]() {
			Con->DG->*member = cb->isChecked();
			Con->DG->bSaveGame();
			WRefresh();
			Bro->postChatEventMIS(Con->DG->sGameID, "global");
			});
		};
	*/
	cMain = new Wt::WContainerWidget();
	waLink = new Wt::WAnchor();
	waLink->setText("<h5> Your Admin Link </h5>");

	MISD("#0");

	cMain = new Wt::WContainerWidget();
	cMain->setMaximumSize(900, Wt::WLength::Auto);
		
	MISD("#1");

	wtTabelleBoosterSettings = new Wt::WTable();
	wtTabellePlayer = new Wt::WTable();	
	wtTabelleDraftBooster = new Wt::WTable();

	wcAmountCardsFromBoosterForPlayer = new Wt::WComboBox();
	wcAmountCardsFromBoosterBeforBurn = new Wt::WComboBox();
	wcStartDraft = new Wt::WCheckBox();

	wtGameID = new Wt::WText("");
	wtAdminID = new Wt::WText("");

	wbSave = new Wt::WPushButton("Save All Settings");
	wbAddPlayer = new Wt::WPushButton("Add Player");
	wbGenerateBoosters = new Wt::WPushButton("Create Boosters");
	
	MISD("#11");
		
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtGameID)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtAdminID)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(waLink)));

	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<h4> Main Settings </h4>"))));
	Wt::WTable* wtTempTable = new Wt::WTable();
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtTempTable)));
	unsigned int iRow = 0;
	wtTempTable->elementAt(iRow, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Amount of cards from one Booster for a single Player"))));
	wtTempTable->elementAt(iRow, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wcAmountCardsFromBoosterForPlayer)));
	iRow++;	
	wtTempTable->elementAt(iRow, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Amount of cards from one Booster befor it gets removed"))));
	wtTempTable->elementAt(iRow, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wcAmountCardsFromBoosterBeforBurn)));
	iRow++;
	wtTempTable->elementAt(iRow, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Start Draft"))));
	wtTempTable->elementAt(iRow, 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wcStartDraft)));
	iRow++;


	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<h4> Booster Settings </h4>"))));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtTabelleBoosterSettings)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<h4> Player Settings </h4>"))));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtTabellePlayer)));	
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wbAddPlayer)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wbGenerateBoosters)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wbSave)));
	cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtTabelleDraftBooster)));
	
	//cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wfuDropZone)));
	//cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtStatus)));
	//cMain->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wtReplayResultCard)));
	
	MISD("#3");
	wcAmountCardsFromBoosterForPlayer->addItem("1");
	wcAmountCardsFromBoosterForPlayer->addItem("2");
	wcAmountCardsFromBoosterForPlayer->addItem("3");
	wcAmountCardsFromBoosterForPlayer->addItem("4");
	wcAmountCardsFromBoosterForPlayer->addItem("5");
	wcAmountCardsFromBoosterForPlayer->addItem("6");
	wcAmountCardsFromBoosterForPlayer->addItem("7");
	wcAmountCardsFromBoosterForPlayer->addItem("8");



	MISD("#4");
	//bindCheckBox(wcStartDraft, &Draft_Game::bStartDraft);

	wbSave->clicked().connect(std::bind([=]() {
		//FixAndSavePlayer();
		//FixAndSaveBoosterSettings();		
		WRefresh();
		Con->DG->bSaveGame();
		Bro->postChatEventMIS(Con->DG->sGameID, "BoosterSettings");
		Bro->postChatEventMIS(Con->DG->sGameID, "player");
		//WRefresh(); //Part of comet send????
		}));
	wbAddPlayer->clicked().connect(std::bind([=]() {
		Con->DG->AddPlayer();
		//FixAndSavePlayer();
		//FixAndSaveBoosterSettings();
		WRefresh();
		Con->DG->bSaveGame();
		Bro->postChatEventMIS(Con->DG->sGameID, "BoosterSettings");
		Bro->postChatEventMIS(Con->DG->sGameID, "player");
		WRefresh(); //Part of comet send????
	}));
	wbGenerateBoosters->clicked().connect(std::bind([=]() {
		CreateBoosters();
		//FixAndSaveDraftBooster();
		WRefresh();
		Con->DG->bSaveGame();
		Bro->postChatEventMIS(Con->DG->sGameID, "DraftBooster");
		//WRefresh(); //Part of comet send????
		}));

	wcAmountCardsFromBoosterForPlayer->changed().connect(std::bind([=]() {
		Con->DG->iAmountCardsFromBoosterForPlayer = atoi(WSTRINGtoSTRING(wcAmountCardsFromBoosterForPlayer->currentText()).c_str());
		UpdateCombo();
		Con->DG->bSaveGame();
		}));
	wcAmountCardsFromBoosterBeforBurn->changed().connect(std::bind([=]() {
		Con->DG->iAmountCardsFromBoosterBeforBurn = atoi(WSTRINGtoSTRING(wcAmountCardsFromBoosterBeforBurn->currentText()).c_str());
		Con->DG->bSaveGame();
		}));
	

	MISD("#4");
	/*
	unsigned int iCol = 0;
	wtTabelle->elementAt(0, iCol)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Multi Add"))));
	wtTabelle->elementAt(1, iCol)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Multi Rem"))));
	wtTabelle->elementAt(0, iCol)->setColumnSpan(2);
	wtTabelle->elementAt(1, iCol)->setColumnSpan(2);

	wtTabelle->elementAt(2, iCol++)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("PlayerID"))));	
	wtTabelle->elementAt(2, iCol++)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Player Name"))));
	*/

	/*
	for (unsigned int i = 0; i < Bro->J->EnumBoosters.size(); i++)
	{
		MISD(Bro->J->EnumBoosters[i].first);
		Tabel_Booster.push_back(new Draft_Booster_Struct(
			wtTabelleBooster->insertColumn(wtTabelleBooster->columnCount()),
			Bro->J->EnumBoosters[i].first, 
			Bro->L->sBOOSTER_PATH));
		MISD(i);		
	}
	*/

	MISD("#44");
	unsigned int iCol = 0;
	wtTabellePlayer->elementAt(0, iCol++)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("PlayerID"))));
	wtTabellePlayer->elementAt(0, iCol++)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("PlayerName"))));
	wtTabellePlayer->elementAt(0, iCol++)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Delete"))));
	wtTabellePlayer->elementAt(0, iCol++)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Mesage"))));
	wtTabellePlayer->elementAt(0, iCol++)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("Link"))));

	MISD("#4");

	//wtTabelle->columnAt(1)->setWidth(160);

	MISD("#5");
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
		wtReplayResultCard->clear();

		if (WA->NewReplay(WSTRINGtoSTRING(wfuDropZone->spoolFileName())))
		{
			switch (WA->TomeAnalyser(wtReplayResultCard, Con->BroGameID))
			{
			case 0: wtStatus->setText("<h3 style='color:Green;'>All OK</h3>");	
				break;
			case 1: wtStatus->setText("<h3 style='color:Tomato;'>Error: Could not match Players</h3>");
				break;
			case 2: wtStatus->setText("<h3 style='color:Tomato;'>Error: A not allowed Card was player</h3>");
				break;
			}	
		}
		else wtStatus->setText("<h4> An error has occurred </h4> <h4> You may want to contact Ultralord </h4> \n");	
	});
	*/

	MISE;
}

void WEB_Draft_Admin::WRefresh()
{
	MISS;

	if (Con->DG == NULL)
	{
		MISEA("WTF !!!");
		return;
	}

	//unsigned int iCol = 0;
	//std::vector<std::pair<std::string, std::string>> EnumBoosters = Bro->J_GetEnum("EnumBoosters");
	//std::vector<WEB_Tome_Player *> Tabel_Player;
	MISD("#1");
	wtGameID->setText("<h4> Game ID: " + Con->DG->sGameID + "</h4>");
	wtAdminID->setText("<h4> Admin ID: " + Con->DG->sAdminID + "</h4>");
	std::stringstream sLink; 
	sLink<< Bro->L->sWebDraft<<"?gameID="<< Con->DG->sGameID<<"&adminID="<< Con->DG->sAdminID;
	waLink->setLink(Wt::WLink(sLink.str()));
	
	MISD("#2");
	wcAmountCardsFromBoosterForPlayer->setCurrentIndex(wcAmountCardsFromBoosterForPlayer->findText(std::to_string(Con->DG->iAmountCardsFromBoosterForPlayer)));
	UpdateCombo();
	wcAmountCardsFromBoosterBeforBurn->setCurrentIndex(wcAmountCardsFromBoosterBeforBurn->findText(std::to_string(Con->DG->iAmountCardsFromBoosterBeforBurn)));
	
	wcStartDraft->setChecked(Con->DG->bStartDraft);

	MISD("#9");
	FixAndSavePlayer();
	FixAndSaveBoosterSettings();
	FixAndSaveDraftBooster();


	MISD("#3");
	bool bBoosterOK = true;
	unsigned int iBoosterCount;
	for (unsigned int i = 0; i < Con->DG->BoostersSettings.size() && bBoosterOK && Con->DG->vPlayer.size()>0; i++)
	{
		//MISD(Con->DG->BoostersSettings[i].first);
		//MISD(Con->DG->BoostersSettings[i].second);
		iBoosterCount = 0;
		for (auto B : Con->DG->vBoosters)
			if (B->sType == Con->DG->BoostersSettings[i].first)iBoosterCount++;
		//MISD(iBoosterCount);

		bBoosterOK = iBoosterCount / Con->DG->vPlayer.size() == Con->DG->BoostersSettings[i].second;
	}
	if (bBoosterOK)	wbGenerateBoosters->disable();			
	else wbGenerateBoosters->enable();

	if (Con->DG->bStartDraft)
	{
		//IF Pulled CARDS > 0
		wcAmountCardsFromBoosterForPlayer->disable();
		wcAmountCardsFromBoosterBeforBurn->disable();
		//wbAddPlayer->disable();
		wcStartDraft->disable();
	}

	MISE;
}

void WEB_Draft_Admin::FixAndSavePlayer()
{
	MISS;
	bool bFound;

	//Add New 
	for each (Player * iDP in Con->DG->vPlayer)
	{
		MISD("Start: " + std::to_string(iDP->PlayerID));

		bFound = false;
		for each (Draft_Player_Struct * iDPS in Tabel_Player)
			if (iDP->PlayerID == atoi(WSTRINGtoSTRING(iDPS->wtPlayerID->text()).c_str()))
			{
				iDP->Name = WSTRINGtoSTRING(iDPS->wlPlayerName->text());
				bFound = true;
				break;
			}

		MISD("bFound: " + std::to_string(bFound));
		if (bFound == true)continue;
		else
		{
			Tabel_Player.push_back(new Draft_Player_Struct(iDP));
			wtTabellePlayer->insertRow(wtTabellePlayer->rowCount(), std::unique_ptr<Wt::WTableRow>(std::move(Tabel_Player[Tabel_Player.size() - 1]->wrRow)));
			Tabel_Player[Tabel_Player.size() - 1]->FILL();
			Tabel_Player[Tabel_Player.size() - 1]->wbDel->clicked().connect(std::bind([=]() {
				//Remove Boosters
				for (std::vector<Tome_Booster*>::iterator it = Con->DG->vBoosters.begin(); it != Con->DG->vBoosters.end();)
					if (iDP->PlayerID == (*it)->FirstDraftPlayer)
					{
						Con->DG->vBoosters.erase(it);
					}
					else  ++it;
				//Remove Player
				for (std::vector<Player*>::iterator it = Con->DG->vPlayer.begin(); it != Con->DG->vPlayer.end();)
					if (iDP->PlayerID == (*it)->PlayerID)
					{
						Con->DG->vPlayer.erase(it);
					}
					else  ++it;

				//FixAndSavePlayer();
				WRefresh();
				Con->DG->bSaveGame();
				Bro->postChatEventMIS(Con->DG->sGameID, "player");				
				}));

			Tabel_Player[Tabel_Player.size() - 1]->wbMes->clicked().connect(std::bind([=]() {
				Wt::WApplication::instance()->doJavaScript(Wt::WApplication::instance()->javaScriptClass() + ".CopyToClip('" +
					"Hello " + iDP->Name + ", " +
					"welcome to the Draft Fight! The GameID is: " + Con->DG->sGameID + " " +
					"and you PlayerID is: " + std::to_string(iDP->PlayerID) + " " +
					"But you can just use this link: " +
					Bro->L->sWebTome + "?gameID=" + Con->DG->sGameID + "&playerID=" + std::to_string(iDP->PlayerID) +
					"');");
				}));

			Tabel_Player[Tabel_Player.size() - 1]->waLink->setLink(Wt::WLink(Bro->L->sWebDraft + "?gameID=" + Con->DG->sGameID + "&playerID=" + std::to_string(iDP->PlayerID)));
		}
	}
	MISD("###");
	//remove Dell
	for (std::vector<Draft_Player_Struct*>::iterator it = Tabel_Player.begin(); it != Tabel_Player.end();)
	{
		MISD(WSTRINGtoSTRING((*it)->wtPlayerID->text()));
		bFound = false;
		for each (Player * iTP in Con->DG->vPlayer)
			if (iTP->PlayerID == atoi(WSTRINGtoSTRING((*it)->wtPlayerID->text()).c_str()))
			{
				bFound = true;
				break;
			}
		if (bFound == false)
		{
			wtTabellePlayer->removeRow((*it)->wrRow->rowNum());
			it = Tabel_Player.erase(it);
		}
		else  ++it;
	}
	MISE;
}


void WEB_Draft_Admin::FixAndSaveBoosterSettings()
{
	MISS;
	bool bFound;

	//Add New 
	for (unsigned int i = 0; i < Con->DG->BoostersSettings.size(); i++)
	{
		bFound = false;
		for each (auto iDBS in Tabel_BoosterSettings)
			if (Con->DG->BoostersSettings[i].first == iDBS->sID)
			{
				//MISD("BS Updated");
				//MISD(atoi(WSTRINGtoSTRING(iDBS->wlAmount->text()).c_str()));
				Con->DG->BoostersSettings[i].second = atoi(WSTRINGtoSTRING(iDBS->wlAmount->text()).c_str());
				bFound = true;
				break;
			}
		
		if (bFound == false)
		{
			//MISD("NEW DBS");
			Tabel_BoosterSettings.push_back(new Draft_BoosterSettings_Struct(
				wtTabelleBoosterSettings->insertColumn(wtTabelleBoosterSettings->columnCount()),
				Con->DG->BoostersSettings[i].first,
				std::to_string(Con->DG->BoostersSettings[i].second),
				Bro->L->sBOOSTER_PATH));
			if (Con->DG->BoostersSettings[i].first == "-3" || Con->DG->BoostersSettings[i].first == "-91" 
				|| Con->DG->BoostersSettings[i].first == "10" || Con->DG->BoostersSettings[i].first == "-2") //no Wild Booster or Reforge or Mini or Rebith
				Tabel_BoosterSettings[Tabel_BoosterSettings.size() - 1]->wlAmount->disable();
			
		}
	}
	MISE;
}

void WEB_Draft_Admin::CreateBoosters()
{
	MISS;

	unsigned int iFounds;
	unsigned int iLfdnr = 0;
	if(Con->DG->vBoosters.size() > 0)iLfdnr = Con->DG->vBoosters[Con->DG->vBoosters.size() - 1]->iLfdnr + 1;

	for (auto P : Con->DG->vPlayer)
	{
		for (auto BS : Con->DG->BoostersSettings)
		{
			//MISD("#############");
			//MISD("vBoosters:" + std::to_string(Con->DG->vBoosters.size()));
			//MISD("BS.first" + BS.first);
			//MISD("BS.second" + std::to_string(BS.second));

			iFounds = 0;
			for (std::vector<Tome_Booster*>::iterator it = Con->DG->vBoosters.begin(); it != Con->DG->vBoosters.end();)
			{
				if ((*it)->sType == BS.first && (*it)->FirstDraftPlayer == P->PlayerID)
				{
					//Zuviele booster
					if (iFounds >= BS.second)
					{
						it = Con->DG->vBoosters.erase(it);
						continue;
					}
					else
					{
						iFounds++;
					}
				}
				++it;
			}
			MISD("iFounds" + std::to_string(iFounds));
			//Booster fehlen
			for (; iFounds < BS.second; iFounds++)
			{
				Con->DG->vBoosters.push_back(Bro->J->OpenBooster(BS.first, Con->DG->vBoosters));
				Con->DG->vBoosters[Con->DG->vBoosters.size() - 1]->iLfdnr = iLfdnr++;
				Con->DG->vBoosters[Con->DG->vBoosters.size() - 1]->FirstDraftPlayer = P->PlayerID;
				Con->DG->vBoosters[Con->DG->vBoosters.size() - 1]->NextDraftPullPlayer = P->PlayerID;
			}
		}
	}
	
	MISE;
}

void WEB_Draft_Admin::FixAndSaveDraftBooster()
{
	MISS;

	unsigned int iRow = 0;
	Wt::WPushButton* wbDel;


	wtTabelleDraftBooster->clear();
	for (auto B : Con->DG->vBoosters)
	{
		wtTabelleDraftBooster->elementAt(iRow, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(DrawImg(Bro->L->sBOOSTER_PATH + B->sType + ".png", Card_Size_X, Card_Size_Y))));
		wtTabelleDraftBooster->elementAt(iRow + 1, 0)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(B->iLfdnr)))));
		wtTabelleDraftBooster->elementAt(iRow + 1, 0)->setContentAlignment(Wt::AlignmentFlag::Center | Wt::AlignmentFlag::Middle);
		for (unsigned int i = 0; i < B->vCards.size(); i++)
		{
			wtTabelleDraftBooster->elementAt(iRow, i + 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(
				DrawImg(Bro->J->GetImage(
					B->vCards[i]->cardId,
					3,
					3,
					Big,
					false),
					Card_Size_X, Card_Size_Y
				))));
			wtTabelleDraftBooster->elementAt(iRow + 1, i + 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(std::to_string(B->vCards[i]->PlayerID)))));
			wtTabelleDraftBooster->elementAt(iRow + 1, i + 1)->setContentAlignment(Wt::AlignmentFlag::Center | Wt::AlignmentFlag::Middle);
		}

		wbDel = new Wt::WPushButton("DEL");
		wtTabelleDraftBooster->elementAt(iRow, 9)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(wbDel)));		
		wbDel->clicked().connect(std::bind([=]() {
			for (std::vector<Tome_Booster*>::iterator it = Con->DG->vBoosters.begin(); it != Con->DG->vBoosters.end();)
				if (B->iLfdnr == (*it)->iLfdnr)
				{
					Con->DG->vBoosters.erase(it);
				}
				else  ++it;

			//FixAndSavePlayer();
			WRefresh();
			Con->DG->bSaveGame();
			Bro->postChatEventMIS(Con->DG->sGameID, "DraftBooster");
			}));

		iRow += 2;
	}


	MISE;
}

void WEB_Draft_Admin::UpdateCombo()
{
	MISS;
	std::string sOldValue = WSTRINGtoSTRING(wcAmountCardsFromBoosterBeforBurn->currentText());

	wcAmountCardsFromBoosterBeforBurn->clear();
	switch (atoi(WSTRINGtoSTRING(wcAmountCardsFromBoosterForPlayer->currentText()).c_str()))
	{
	case 1:
		wcAmountCardsFromBoosterBeforBurn->addItem("1");
		wcAmountCardsFromBoosterBeforBurn->addItem("3");
		wcAmountCardsFromBoosterBeforBurn->addItem("5");
		wcAmountCardsFromBoosterBeforBurn->addItem("7");
	case 2:
		wcAmountCardsFromBoosterBeforBurn->addItem("2");
		wcAmountCardsFromBoosterBeforBurn->addItem("6");
	case 4:
		wcAmountCardsFromBoosterBeforBurn->addItem("4");
	case 8:
		wcAmountCardsFromBoosterBeforBurn->addItem("8");
		break;
	case 3:
		wcAmountCardsFromBoosterBeforBurn->addItem("3");
	case 6:
		wcAmountCardsFromBoosterBeforBurn->addItem("6");
		break;
	case 5:
	case 7:
		wcAmountCardsFromBoosterBeforBurn->addItem(wcAmountCardsFromBoosterForPlayer->currentText());
	}
	if(wcAmountCardsFromBoosterBeforBurn->findText(sOldValue) == -1)wcAmountCardsFromBoosterBeforBurn->setCurrentIndex(wcAmountCardsFromBoosterBeforBurn->count());
	else wcAmountCardsFromBoosterBeforBurn->setCurrentIndex(wcAmountCardsFromBoosterBeforBurn->findText(sOldValue));

	MISE;
}