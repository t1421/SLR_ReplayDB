#define DF_Debug

#include "..\..\incl\Broker.h"

#include "..\..\incl\Replay.h" 
#include "..\..\incl\Utility.h" 
#include "..\..\incl\CardBaseSMJ.h" 
#include "..\..\incl\LOAD.h" 

#include "..\..\incl\WEB_Analyser\WEB_Analyser.h"
#if defined BrokerWeb
#include "..\..\incl\WEB_Analyser\WEB_Analyser_Head.h"
#include "..\..\incl\WEB_Analyser\WEB_Analyser_Deck.h"
#include "..\..\incl\WEB_Analyser\WEB_Analyser_Acti.h"
#endif

#if defined BrokerTome
#include "..\..\incl\WEB_Tome\Tome_Game.h"
#include "..\..\incl\WEB\WEB_Utility.h"
#endif

#if defined BrokerLotto
#include "..\..\incl\WEB_Lotto\LottoWeek.h"
#endif

#include <Wt/WImage.h>
#include <Wt/WCheckBox.h>
#include <Wt/WColor.h>
#include <Wt/WCssDecorationStyle.h>
#include <algorithm>
#include <Wt/WStandardItemModel.h>


class NumericItem : public Wt::WStandardItem {
public:
	virtual std::unique_ptr<Wt::WStandardItem> clone() const override {
		return std::make_unique<NumericItem>();
	}

	virtual void setData(const Wt::cpp17::any &data, Wt::ItemDataRole role = Wt::ItemDataRole::User) override {
		Wt::cpp17::any dt;

		if (role == Wt::ItemDataRole::Edit) {
			std::string s = Wt::asString(data).toUTF8();
			char *endptr;
			double d = strtod(s.c_str(), &endptr);
			if (*endptr == 0)
				dt = Wt::cpp17::any(d);
			else
				dt = data;
		}

		Wt::WStandardItem::setData(data, role);
	}
};




#define SCard_Size_X 92
#define SCard_Size_Y 127
#define BOT4_IMG_SIZE 25

bool comparePlayerID(const unsigned long long a, const unsigned long long b)
{
	return a < b;
}

broker *(WEB_Analyser::Bro) = NULL;

WEB_Analyser::WEB_Analyser(): R(new Replay()), WA_Debug(false), WA_Admin(false)
{
	MISS;
	
	ActionSum* ActionSum_Tmp;
	for (unsigned int i = 4000; i <= 4045; i++)
	{
		ActionSum_Tmp = new ActionSum();
		ActionSum_Tmp->ActionID = i;
		ActionSum_Tmp->sActionName = R->SwitchType(i);
		ActionSum_Tmp->iCount = 0;
#if defined BrokerTome || defined BrokerWeb || defined BrokerLotto
		ActionSum_Tmp->wcBox = new Wt::WCheckBox();
		ActionSum_Tmp->wcBox->setChecked(true);
#endif
		ActionSums.push_back(ActionSum_Tmp);
	}
	
	
#if defined BrokerWeb
	MISD("#1");
	Head = new WEB_Analyser_Head(this);
	Deck = new WEB_Analyser_Deck(this);
	Acti = new WEB_Analyser_Acti(this);
	
	
	//Soul
	EventBuildings10.push_back(std::make_pair(4, 1454));
	EventBuildings10.push_back(std::make_pair(4, 1455));
	//Fountain
	EventBuildings10.push_back(std::make_pair(5, 1453));
	EventBuildings10.push_back(std::make_pair(5, 1452));
	//Nihil
	//EventBuildings10.push_back(std::make_pair(6, 1460));
	//EventBuildings10.push_back(std::make_pair(6, 1462));
	//Flesh
	EventBuildings10.push_back(std::make_pair(7, 1457));
	EventBuildings10.push_back(std::make_pair(7, 1458));
	//Garden
	EventBuildings10.push_back(std::make_pair(8, 1456));
	//EventBuildings10.push_back(std::make_pair(8, 1461));
	//Wheels
	EventBuildings10.push_back(std::make_pair(9, 1449)); //1
	EventBuildings10.push_back(std::make_pair(10, 1450)); //2
	EventBuildings10.push_back(std::make_pair(11, 1451)); //3
	//MO
	EventBuildings10.push_back(std::make_pair(12, 1448)); //Green
	EventBuildings10.push_back(std::make_pair(13, 1489)); //Yellow
	//Disrupt
	EventBuildings10.push_back(std::make_pair(14, 1466));
	EventBuildings10.push_back(std::make_pair(14, 1465));
	EventBuildings10.push_back(std::make_pair(14, 1467));
	//Keep
	EventBuildings10.push_back(std::make_pair(15, 1468));
	EventBuildings10.push_back(std::make_pair(15, 1470));
	EventBuildings10.push_back(std::make_pair(15, 1469));
	EventBuildings10.push_back(std::make_pair(15, 1482));
	//Infernal
	EventBuildings10.push_back(std::make_pair(16, 1462));
	EventBuildings10.push_back(std::make_pair(16, 1463));
	EventBuildings10.push_back(std::make_pair(16, 1464));
	EventBuildings10.push_back(std::make_pair(16, 1481));
	//Mask
	EventBuildings10.push_back(std::make_pair(17, 1459));
	EventBuildings10.push_back(std::make_pair(17, 1461));
	EventBuildings10.push_back(std::make_pair(17, 1460));
	EventBuildings10.push_back(std::make_pair(17, 1480));

	//Starting cards
	StartingCards = { 253,254,287,288,289,302,303,345,346,354,356,361,362,366,379,444,529,651,673,700,705,707,708,728,774,782,819,820,829,836,933,962,1004,1184,1197,1209,1223,1241,1283,1287,1292,1295,1307,1326,1394,1495,1549,1581,1599,1608,1664 };

	//Free PvP Cards
	FreePvPCards = { 706,303,404,970,740,979,406,558,434,405,1235,618,1187,304,716,562,408,1348,828,932,1666,1640,442,663,1683,750,972,1004,345,1624,1242,620,728,1278,1413,344,366,402,1443,1316,1669,1549,1200,1670,820,723,354,962,1189,1569,1563,674,1391,362,416,361,547,1123,1240,427,702,796,431,724,418,1262,1326,1573,1194,1485,1122,1680,1219,703,1451,1227,288,365,367,787,789,1117,1192,786,826,1468,1538,357,661,744,287,827,364,1540,1120,672,254,346,1237,375,1484,373,1676,255,378,377,957,1290,387,290,841 };
	
	
#endif
	MISE;
}

void WEB_Analyser::ReNewTaps()
{
	MISS;
#if defined BrokerWeb
	Head = new WEB_Analyser_Head(this);
	Deck = new WEB_Analyser_Deck(this);
	Acti = new WEB_Analyser_Acti(this);
#endif
	MISE;
}

bool WEB_Analyser::isOK() 
{ 
	return R->OK; 
};

bool WEB_Analyser::NewReplay(std::string sFile)
{
	R = new Replay();
	if(R->LoadPMV(sFile))return getData();
	else return false;
}

bool WEB_Analyser::getData()
{
	MISS;

	Players.clear();
	Actions.clear();

	Player *Player_Temp;
	Card *Card_Temp;
	ActionWeb *Action_Temp;

	unsigned int CardLoop;
	bool Found;

	for (unsigned int i = 0; i < R->PlayerMatrix.size(); i++)
	{
		MISD(std::to_string(R->PlayerMatrix[i]->Deck.size()));
		Player_Temp = new Player;
		//Player_Temp = R->PlayerMatrix[i];
		Player_Temp->Name = R->PlayerMatrix[i]->Name;
		Player_Temp->PlayerID = R->PlayerMatrix[i]->PlayerID;
		Player_Temp->ActionPlayer = R->PlayerMatrix[i]->ActionPlayer;
		Player_Temp->GroupID = R->PlayerMatrix[i]->GroupID;
		Player_Temp->IDinGroup = R->PlayerMatrix[i]->IDinGroup;
		Player_Temp->Type = R->PlayerMatrix[i]->Type;		
#if defined BrokerTome || defined BrokerWeb || defined BrokerLotto
		Player_Temp->wcBox = new Wt::WCheckBox(Player_Temp->Name);
		Player_Temp->iActionCount = 0;
		Player_Temp->wcBox->setChecked(true);
#endif
		Player_Temp->Deck.clear();
		for (unsigned int j = 0; j < R->ActionMatrix.size(); j++)
		{
			if (R->ActionMatrix[j]->PlayerID != R->PlayerMatrix[i]->PlayerID)continue;
			if (R->ActionMatrix[j]->Type != 4012 //Building
				&& R->ActionMatrix[j]->Type != 4011 //Spell 2
				&& R->ActionMatrix[j]->Type != 4010 //Spell 1
				&& R->ActionMatrix[j]->Type != 4009 //Unit
				&& R->ActionMatrix[j]->Type != 4044 //TW SWITCH
				)continue;

			Found = false;
			for (CardLoop = 0; CardLoop < Player_Temp->Deck.size(); CardLoop++)
				if (Player_Temp->Deck[CardLoop]->CardID == R->ActionMatrix[j]->Card)
				{
					Found = true;
					break;
				}

			if (Found == false)
			{
				//MISD("ADD   :" + std::to_string(R->ActionMatrix[j]->Card));
				Card_Temp = new Card;
				Card_Temp->CardID = R->ActionMatrix[j]->Card;
				Card_Temp->Charges = R->ActionMatrix[j]->Charges;
				Card_Temp->Upgrade = R->ActionMatrix[j]->Upgrade;
				Card_Temp->count = 0;
				Player_Temp->Deck.push_back(Card_Temp);
			}
			Player_Temp->Deck[CardLoop]->count++;
		}

		//Get Deck of Hosting Player
		if (R->PlayerMatrix[i]->PlayerID == R->PMVPlayerID)
		{
			MISD(std::to_string(R->PlayerMatrix[i]->Deck.size()));
			for (int j = 0; j < R->PlayerMatrix[i]->Deck.size(); j++)
			{
				Found = false;
				for (CardLoop = 0; CardLoop < Player_Temp->Deck.size(); CardLoop++)
					if (Player_Temp->Deck[CardLoop]->CardID == R->PlayerMatrix[i]->Deck[j]->CardID)
					{
						Found = true;
						break;
					}

				if (Found == false)
				{
					//MISD("ADD   :" + std::to_string(R->ActionMatrix[j]->Card));
					Card_Temp = new Card;
					Card_Temp->CardID = R->PlayerMatrix[i]->Deck[j]->CardID;
					Card_Temp->Charges = R->PlayerMatrix[i]->Deck[j]->Charges;
					Card_Temp->Upgrade = R->PlayerMatrix[i]->Deck[j]->Upgrade;
					Card_Temp->count = 0;
					Player_Temp->Deck.push_back(Card_Temp);
				}

			}

		}

		Players.push_back(Player_Temp);
	}

	MISD("#2");
	for (unsigned int i = 0; i < ActionSums.size(); i++)
	{
		ActionSums[i]->iCount = 0;
#if defined BrokerTome || defined BrokerWeb || defined BrokerLotto
		ActionSums[i]->wcBox = new Wt::WCheckBox();
		ActionSums[i]->wcBox->setChecked(true);
#endif
	}

	for (unsigned int i = 0; i < R->ActionMatrix.size(); i++)
	{
		if ((R->ActionMatrix[i]->Type == 4001 ||
			R->ActionMatrix[i]->Type == 4003 ||
			R->ActionMatrix[i]->Type == 4004 ||
			R->ActionMatrix[i]->Type == 4005 ||
			R->ActionMatrix[i]->Type == 4008 ||
			R->ActionMatrix[i]->Type == 4016 ||
			R->ActionMatrix[i]->Type == 4017 ||
			R->ActionMatrix[i]->Type == 4018 ||
			R->ActionMatrix[i]->Type == 4021 ||
			R->ActionMatrix[i]->Type == 4022 ||
			R->ActionMatrix[i]->Type == 4023 ||
			R->ActionMatrix[i]->Type == 4024 ||
			R->ActionMatrix[i]->Type == 4025 ||
			R->ActionMatrix[i]->Type == 4026 ||
			R->ActionMatrix[i]->Type == 4032 ||
			R->ActionMatrix[i]->Type == 4045) && WA_Debug==false
			) continue;

		Action_Temp = new ActionWeb();
		Action_Temp->Time = R->ActionMatrix[i]->Time;
		Action_Temp->sActionName = R->SwitchType(R->ActionMatrix[i]->Type);
		Action_Temp->sPlayerName = GetPlayerName(R->ActionMatrix[i]->PlayerID);
		
		switch (R->ActionMatrix[i]->Type)
		{
		case 4002:
			//Action_Temp->WImage = Pfeil / Türe
			break;
		case 4004: //12 Player Map Special	(Sync von Maps 1 bis 3 ? )		// Anzahl von Gegnern auf der Map?					
			Action_Temp->Info = R->ActionMatrix[i]->AdditionalInfo;
			break;
		case 4006: //GOLD	
			//Action_Temp->WImage GOLD Truhe
			Action_Temp->Info = R->ActionMatrix[i]->AdditionalInfo + " Gold";
			break;
		case 4007: //Objective OK 
			//Action_Temp->WImage HAKEN
			Action_Temp->Info = "ID: " + R->ActionMatrix[i]->AdditionalInfo;
			break;
		case 4009: //summon unit
		case 4010: //cast spell
		case 4011: //cast line spell
		case 4012: //cast building
		case 4044: // TW Unit Switch
			//Action_Temp->WImage Card
			Action_Temp->Info = Bro->J->GetSMJCard(R->ActionMatrix[i]->Card)->cardName;
			break;
		case 4013: //move unit
			//Action_Temp->WImage = Pfeil ? Way Point
			break;
		case 4014: //use unit ability
		    //Action_Temp->WImage = ???
			Action_Temp->Info = "ID: " + R->ActionMatrix[i]->AdditionalInfo;
			break;
		case 4015: //attack
			//Action_Temp->WImage = Schwert
			break;
		case 4019: //stop unit
			//Action_Temp->WImage = Hand
			break;
		case 4020: //hold unit position
			//Action_Temp->WImage = Schild
			break;
		case 4027: // PING (Meet / Help / ...)
		    //Action_Temp->WImage = Ping
			break;
		case 4028: //toggle wall gate
				   //Action_Temp->WImage = Gate
			break;
		case 4029: //build wall
				   //Action_Temp->WImage = WALL
			break;
		case 4030: //create mana
				   //Action_Temp->WImage = WELL
			break;
		case 4031: //create orb
				   //Action_Temp->WImage = Orb Coloro
			if (WA_Debug) Action_Temp->Info = R->ActionMatrix[i]->AdditionalInfo;
			else switch (atoi(R->ActionMatrix[i]->AdditionalInfo.substr(0, R->ActionMatrix[i]->AdditionalInfo.find(";")).c_str()))
			{
			case 1: Action_Temp->Info = "Shadow"; break;
			case 2: Action_Temp->Info = "Nature"; break;
			case 3: Action_Temp->Info = "Frost"; break;
			case 4: Action_Temp->Info = "Fire"; break;
			}
			break;
		case 4033: //Unit move on Wall
				   //Action_Temp->WImage = Pfeil auf Wall
			break;
		case 4034: //Switch Abbility (Stone Tempest)
				   //Action_Temp->WImage = ???
			Action_Temp->Info = "ID: " + R->ActionMatrix[i]->AdditionalInfo;
			break;
		case 4035: //Trigger Reparier
				   //Action_Temp->WImage = Hammer
			break;
		case 4036: //Move unit in decomposer // TESTEN ander key wenn man die abbiliti nutzt?
				   //Action_Temp->WImage = decomposer abbility
			break;
		case 4037: //Place Nexus Exit (oder generell Bulding?) // TESTEN T4 Schatten			
				   //Action_Temp->WImage = NexusAbbylity 1
			break;
		case 4038: //Use Tunnel
				   //Action_Temp->WImage = Move Tunell icon
			break;
		case 4039: // Switch Tunnel
				   //Action_Temp->WImage = Switch icon
			break;
		case 4040: // Switch Nexusportal Back
				   //Action_Temp->WImage = NexusAbbylity 2
			break;

		case 4041: //Killed own Unit
				   //Action_Temp->WImage = toten kopf
			break;
		case 4042: // Placing Altar Of Chaos Totem
				   //Action_Temp->WImage = Chaos Icon
			break;
		case 4043: // go to Gold but not able to collect
				   //Action_Temp->WImage = Gold mit X
			break;
		//case 4044: // TW Unit Switch
		//		   //Action_Temp->WImage = TW ICON
			break;
		case 4045: // SLR Data
			Action_Temp->Info = R->ActionMatrix[i]->AdditionalInfo;
			break;
		}

		Actions.push_back(Action_Temp);

		ActionSums[R->ActionMatrix[i]->Type - 4000]->iCount++;
	}
	
#if defined BrokerWeb
	Head->newData = true;
	Deck->newData = true;
	Acti->newData = true;
#endif

	MISE;
	return true;
}

std::string WEB_Analyser::GetPlayerName(unsigned long inPlayer)
{
	for (unsigned int i = 0; i < Players.size(); i++)if (Players[i]->PlayerID == inPlayer)return Players[i]->Name;
	return "pl_Enemy1";
}

unsigned long long WEB_Analyser::getPMVPlayerID()
{
	if (!R->OK)return 0;
	return R->PMVPlayerID;
}

unsigned long long WEB_Analyser::getPlaytime()
{
	if (!R->OK)return 0;
	return R->Playtime;
}

std::string WEB_Analyser::getMapName()
{
	if (!R->OK)return "";
	return R->MapName;
}

std::string WEB_Analyser::switchColor(unsigned int iIN)
{
	switch (iIN)
	{
	case 1: return "Shadow"; break;
	case 2: return "Nature"; break;
	case 3: return "Frost"; break;
	case 4: return "Fire"; break;
	}
	return "???";
}

std::string WEB_Analyser::switchColor(std::string sIN)
{
	return switchColor(atoi(sIN.substr(0, sIN.find(";")).c_str()));
}

#ifndef noSMJImages
void  WEB_Analyser::AddIMG(Wt::WTableCell* wtCell, std::string sValue)
{
	wtCell->setHeight(BOT4_IMG_SIZE);
	wtCell->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WImage("./resources/" + sValue + ".png"))));
	wtCell->widget(0)->setHeight(BOT4_IMG_SIZE);
	wtCell->widget(0)->setWidth(BOT4_IMG_SIZE);
	wtCell->widget(0)->resize(BOT4_IMG_SIZE, BOT4_IMG_SIZE);
	wtCell->widget(0)->setMaximumSize(BOT4_IMG_SIZE, BOT4_IMG_SIZE);

	wtCell->setContentAlignment(Wt::AlignmentFlag::Center | Wt::AlignmentFlag::Middle);
}


void  WEB_Analyser::AddCardIMG(Wt::WTableCell* wtCell, unsigned short CardID, unsigned int Size)
{
	std::string Path = Bro->J->GetImage(CardID, 0, 0, ImgOnly, false);

	wtCell->setHeight(Size);
	wtCell->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WImage(Path))));
	wtCell->widget(0)->setHeight(Size);
	wtCell->widget(0)->setWidth(Size);
	wtCell->widget(0)->resize(Size, Size);
	wtCell->widget(0)->setMaximumSize(Size, Size);

	wtCell->setContentAlignment(Wt::AlignmentFlag::Center | Wt::AlignmentFlag::Middle);
}

#endif



std::string WEB_Analyser::GetTeamID()
{
	std::string sReturn;
	std::vector <unsigned long long> TeamPlayer;
	for (unsigned int i = 0; i < Players.size(); i++)
		if (Players[i]->Type == 1)TeamPlayer.push_back(Players[i]->PlayerID);

	for (unsigned int i = TeamPlayer.size(); i <= 4; i++)TeamPlayer.push_back(0);

	std::sort(TeamPlayer.begin(), TeamPlayer.end(), comparePlayerID);

	for (unsigned int i = 0; i < TeamPlayer.size(); i++)
		sReturn += std::to_string(TeamPlayer[i]) + "#";

	return sReturn;
}

unsigned long WEB_Analyser::getReplayHash()
{
	return R->Unknow3 * 1000 + R->Unknow4;
}

std::size_t WEB_Analyser::getReplayHashV2()
{
	std::size_t seed = 0;
	unsigned  long a;
	boost::hash_combine(seed, R->DifficultyID);
	boost::hash_combine(seed, R->FileVersion);
	boost::hash_combine(seed, R->GameVersion);
	boost::hash_combine(seed, R->Seed);
	boost::hash_combine(seed, R->MapID);
	boost::hash_combine(seed, R->PlayModeID);
	boost::hash_combine(seed, R->MinLeaveGame);
	boost::hash_combine(seed, R->Unknow3);
	boost::hash_combine(seed, R->Unknow4);
	return seed;
}

bool WEB_Analyser::SaveReplay(std::string sFile)
{
	return R->SavePMV(sFile);
}

#if defined BrokerTome

int WEB_Analyser::TomeAnalyser(Wt::WTable *wtReplayResultCard, unsigned int iGameID)
{
	MISS;
	unsigned int iRow;
	unsigned int iCol = 0;
	bool CardError = false;
	int PlayerError = 0;
	std::string sPlayer = "";
	bool CardOK;

	for (unsigned int i = 0; i < Players.size(); i++)
	{
		if (Players[i]->Type != 1)continue;
		iRow = 0;
		wtReplayResultCard->elementAt(iRow++, iCol)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText(Players[i]->Name))));
		//for (unsigned int j = 0; j < Bro->vTomeGames[Con->BroGameID]->vPlayer.size(); j++)
		for each (Tome_Player* TP in Bro->vTomeGames[iGameID]->vPlayer)
		{
			if (TP->sPlayerName == Players[i]->Name)
			{
				for each (Card* RD in Players[i]->Deck)
				{
					if (RD->count == 0)continue;
					wtReplayResultCard->elementAt(iRow, iCol)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(
						DrawImg(Bro->J->GetImage(
							RD->CardID,
							3,
							4,
							Big,
							false),
							SCard_Size_X, SCard_Size_Y
						))));

					CardOK = false;
					for each(Tome_Booster* TP_TB in TP->vBoosters)
						for each(auto& TP_TB_TC in TP_TB->vCards)
						{
							if (TP_TB_TC->cardId == RD->CardID)
							{
								CardOK = true;
								break;
							}
						}
					if (CardOK)wtReplayResultCard->elementAt(iRow, iCol + 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<h3 style='color:Green;'>OK</h3>"))));
					else wtReplayResultCard->elementAt(iRow, iCol + 1)->addWidget(std::unique_ptr<Wt::WWidget>(std::move(new Wt::WText("<h3 style='color:Tomato;'>Error</h3>"))));
					if (CardOK == false)CardError = true;

					wtReplayResultCard->elementAt(iRow++, iCol + 1)->setContentAlignment(Wt::AlignmentFlag::Center | Wt::AlignmentFlag::Middle);

					if (sPlayer != Players[i]->Name)
					{
						sPlayer = Players[i]->Name;
						PlayerError++;
					}
				}
			}
		}

		wtReplayResultCard->columnAt(iCol)->setWidth(SCard_Size_X);
		wtReplayResultCard->columnAt(iCol + 1)->setWidth(25);
		iCol += 2;

	}

	
	if (PlayerError<2)
	{
		MISEA("Player");
		return 1;
	}
	if (CardError)
	{
		MISEA("Card");
		return 2;
	}

	MISE;
	return 0;
}

#endif


#if defined BrokerWeb

std::string WEB_Analyser::Kalk_Event0(unsigned long iTimes[RankRowStamps],std::string sMapName)
{
	
	MISS;
	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != sMapName)return "Wrong Map";
	if (R->DifficultyID != 1)return "Wrong Difficulty";
	if (!Check_MIS_WIN() )return "Was not a win";
	if (R->TestStriker())return "please do not abuse your power";

	iTimes[0] = getPlaytime();
	iTimes[2] = usedPower();
	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event2(unsigned long iTimes[RankRowStamps])
{

	MISS;
	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "sss2.map")return "Wrong Map";
	if (R->DifficultyID != 1)return "Wrong Difficulty";
	if (!Check_MIS_WIN())return "Was not a win";
	if (R->TestStriker())return "please do not abuse your power";

	iTimes[0] = getPlaytime();	
	iTimes[2] = usedPower();
	iTimes[1] = iTimes[0] + iTimes[2] / 10;
	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event3(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "sss3.map")return "Wrong Map";
	if (R->DifficultyID != 1)return "Wrong Difficulty";
	if (!Check_MIS_WIN())return "Was not a win";
	if (R->TestStriker())return "please do not abuse your power";

	for (auto A : R->ActionMatrix)
	{
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_WIN;1;")break;
		if (A->Type == 4045 && entry(A->AdditionalInfo, 0) == "4")
			if (entry(A->AdditionalInfo, 1)[0] == 'G')iTimes[0] = STRtoNUM(entry(A->AdditionalInfo, 1));
	}

	iTimes[2] = usedPower();
	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event5(unsigned long iTimes[RankRowStamps], Wt::Chart::WCartesianChart *chart)
{
	MISS;
	chart->setHidden(true);
	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "sss5.map")return "Wrong Map";
	if (R->DifficultyID != 1)return "Wrong Difficulty";
	if (!Check_MIS_WIN())return "Was not a win";
	if (R->TestStriker())return "please do not abuse your power";

	std::vector <std::pair<int, int>> vpChartData;

	for (auto A : R->ActionMatrix)
		if (A->Type == 4045 && entry(A->AdditionalInfo, 0) == "2")
		{
			vpChartData.push_back(std::make_pair(int(A->Time / 10), STRtoNUM(entry(A->AdditionalInfo, 1))));
			if (STRtoNUM(entry(A->AdditionalInfo, 1)) > iTimes[0]) iTimes[0] = STRtoNUM(entry(A->AdditionalInfo, 1));
		}
	
	iTimes[2] = usedPower();
	
	chart->setHidden(false);
	std::shared_ptr<Wt::WStandardItemModel> model = std::make_shared<Wt::WStandardItemModel>(vpChartData.size(), 2);
	std::unique_ptr<NumericItem> prototype = std::make_unique<NumericItem>();
	model->setHeaderData(0, Wt::WString("Time"));
	model->setHeaderData(1, Wt::WString("Units"));

	for (unsigned int iRow = 0; iRow < vpChartData.size(); iRow++)
	{
		model->setData(iRow, 0, vpChartData[iRow].first);
		model->setData(iRow, 1, vpChartData[iRow].second);
	}

	chart->setModel(model);        // set the model
	chart->setXSeriesColumn(0);    // set the column that holds the X data
	chart->setLegendEnabled(true); // enable the legend
	chart->setZoomEnabled(true);
	chart->setPanEnabled(true);
	chart->setCrosshairEnabled(true);
	chart->setAutoLayoutEnabled(true);

	chart->setBackground(Wt::WColor(200, 200, 200));
	
	chart->setType(Wt::Chart::ChartType::Scatter);   // set type to ScatterPlot

	//std::unique_ptr<Wt::Chart::WDataSeries> s = std::make_unique<Wt::Chart::WDataSeries>(1, Wt::Chart::SeriesType::Curve);
	std::unique_ptr<Wt::Chart::WDataSeries> s = std::make_unique<Wt::Chart::WDataSeries>(1, Wt::Chart::SeriesType::Bar);
	s->setShadow(Wt::WShadow(3, 3, Wt::WColor(0, 0, 0, 127), 3));
	chart->addSeries(std::move(s));

	chart->resize(800, 300); // WPaintedWidget must be given explicit size
	//chart->setMargin(10, Wt::Side::Top | Wt::Side::Bottom);
	//chart->setMargin(Wt::WLength::Auto, Wt::Side::Left | Wt::Side::Right);

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event7(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "sss7.map")return "Wrong Map";
	if (R->DifficultyID != 1)return "Wrong Difficulty";
	if (!Check_MIS_WIN())return "Was not a win";
	if (R->TestStriker())return "please do not abuse your power";

	for (auto A : R->ActionMatrix)
		if (A->Type == 4045 && entry(A->AdditionalInfo, 0) == "4")
		{
			if (A->AdditionalInfo == "4;MIS_WIN;1;") break;

			if (entry(A->AdditionalInfo, 1)[0] == 'M' && entry(A->AdditionalInfo, 1)[1] == 'Y')
				iTimes[0] = STRtoNUM(entry(A->AdditionalInfo, 1));
			if (entry(A->AdditionalInfo, 1)[0] == 'O' && entry(A->AdditionalInfo, 1)[1] == 'P')
				iTimes[1] = STRtoNUM(entry(A->AdditionalInfo, 1));
		}

	iTimes[2] = usedPower();

	MISE;
	return "";
}


bool WEB_Analyser::Check_MIS_WIN()
{
	return Check_WIN("4;MIS_WIN;1;");
}

bool WEB_Analyser::Check_WIN(std::string Action)
{
	for (auto A : R->ActionMatrix)if (A->Type == 4045 && A->AdditionalInfo == Action)return true;
	return false;
}

unsigned long long WEB_Analyser::usedPower()
{
	return usedPower(0);
}

unsigned long long WEB_Analyser::usedPower(unsigned long long _PlayerID)
{
	MISS;

	unsigned long long ullReturn = 0;

	for (unsigned int i = 0; i < Players.size(); i++)
	{
		if (Players[i]->Type != 1)continue;
		if(_PlayerID > 0 && Players[i]->PlayerID != _PlayerID) continue;
		//if (Players[i]->PlayerID != getPMVPlayerID())continue;

		for each (Card* C in Players[i]->Deck)
			ullReturn += Bro->J->GetSMJCard(C->CardID)->powerCost[C->Upgrade] * C->count;
	}

	MISE;
	return ullReturn;
}

std::string WEB_Analyser::Kalk_Event8(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "restoringlyr_4.map")return "Wrong Map";
	if (R->DifficultyID != 2)return "Wrong Difficulty";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	bool bWin = false;
	for (auto A : R->ActionMatrix)if (A->Type == 4045 && A->AdditionalInfo == "4;Goal5;1;")bWin = true;
	if (!bWin)return "Was not a win";
	if (R->TestStriker())return "please do not abuse your power";

	iTimes[0] = getPlaytime();
	iTimes[1] = usedPower();
	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event9()
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "20002_pve_02p_into_the_jungle.map" && R->MapName != "20001_pve_02p_unexpected_visitors.map")return "Wrong Map";
	if (R->DifficultyID != 2 && R->DifficultyID != 3)return "Wrong Difficulty";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	bool bWin = false;
	for (auto A : R->ActionMatrix)if (A->Type == 4007 && (  A->AdditionalInfo == "1025" && R->MapName == "20002_pve_02p_into_the_jungle.map"
		                                                 || A->AdditionalInfo == "1009" && R->MapName == "20001_pve_02p_unexpected_visitors.map"))bWin = true;
	if (!bWin)return "Was not a win";
	if (R->TestStriker())return "please do not abuse your power";


	
	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event10(unsigned long iTimes[RankRowStamps])
{

	unsigned int iChecker[27] = { 0 };
	//0 = Time
	//1 = Points ingame
	//2 = Check 1
	//3 = Check 2 
	//4 - 16 Buildings

	MISS;
	MISD("#1")
	if (!R->OK)return "No Replay";
	MISD("#1")
	if (R->MapName != "battle_of_tactics_8.map")return "Wrong Map";
	if (R->DifficultyID != 2 && !WA_Admin)return "Wrong Difficulty";
	//if (R->FileVersion != 270 && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != 400051 && !WA_Admin)return "Wrong GameVersion";
	if (!Check_MIS_WIN() && !WA_Admin)return "Was not a win";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";

	MISD("#1")
	bool go =  false;

	iTimes[0] = getPlaytime();

	for (auto A : R->ActionMatrix)
	{
		if (A->Type == 4045 && entry(A->AdditionalInfo, 1).substr(0, 9) == "mc_Points")
			iTimes[1] = atoi(entry(A->AdditionalInfo, 1).substr(9).c_str());

		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_CHECK1;1;")
			iTimes[2] = A->Time;

		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_CHECK2;1;")
			iTimes[3] = A->Time;

		//GO Button
		if (A->Type == 4014 && A->Time < 600 && A->AdditionalInfo == "2020010;1479")go = true;

		if (A->Type == 4014 && A->Time < 600 && go == false && entry(A->AdditionalInfo, 0) == "2020010")		
			for (unsigned int i = 0; i < EventBuildings10.size(); i++)			
				if (EventBuildings10[i].second == atoi(entry(A->AdditionalInfo, 1).c_str()))
					iChecker[i]++;
			
		
	}
	
	for (unsigned int i = 0; i < EventBuildings10.size(); i++)if(iChecker[i]>0)iTimes[EventBuildings10[i].first]++;


	unsigned int CheckSum = 0;
	//Soul
	if (iTimes[4] == 1)CheckSum += 35;
	if (iTimes[4] == 2)CheckSum += 80;
	//Fountain
	if (iTimes[5] == 1)CheckSum += 35;
	if (iTimes[5] == 2)CheckSum += 80;
	//NIHIL
	//if (iTimes[6] == 1);
	//if (iTimes[6] == 2);
	//Flesh
	if (iTimes[7] == 1)CheckSum += 35;
	if (iTimes[7] == 2)CheckSum += 80;
	//Garden
	if (iTimes[8] == 1)CheckSum += 50;
	//if (iTimes[8] == 2)CheckSum += 80;
	//WHeels
	CheckSum += iTimes[9]  * 50;
	CheckSum += iTimes[10] * 50;
	CheckSum += iTimes[11] * 70;
	//MO
	CheckSum += iTimes[12] * 50;
	CheckSum += iTimes[13] * 70;
	//Discupter
	CheckSum += iTimes[14] * 20;
	//Keep
	CheckSum += iTimes[15] * 30;
	//Infernal
	CheckSum += iTimes[16] * 30;
	//Mask
	CheckSum += iTimes[17] * 30;

	if (CheckSum != iTimes[1] && !WA_Admin)return "Point missmatch, Calk:" + std::to_string(CheckSum) + " Ingame: " + std::to_string(iTimes[1]);


	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event11(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "11105_PvE_01p_EncountersWithTwilight.map")return "Wrong Map";
	if (R->DifficultyID != 2 && !WA_Admin)return "Wrong Difficulty";
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";

	bool isWin = false;
	for (auto A : R->ActionMatrix)if (A->Type == 4045 && A->AdditionalInfo == "4;11105_02_03EndBoss;1;")isWin = true;
	if(!isWin)return "Was not a win";

	unsigned int iDeckLevel = 0;
	for each(Player* P in Players)
		if(P->PlayerID  == R->PMVPlayerID && P->Type == 1)
			for each(Card * C in P->Deck)
			{
				if (C->count <= 0 || C->CardID == 4051) continue;
				//MISD(Bro->J_GetSMJCard(C->CardID)->cardName + "#" + std::to_string(C->count) + "#" + std::to_string(C->Upgrade) + "#" + std::to_string(Bro->J_SwitchCharges(C->CardID, C->Charges)));
				
				iDeckLevel = iDeckLevel + C->Upgrade + Bro->J->SwitchCharges(C->CardID, C->Charges);
				isWin = false;
				for (unsigned int i = 0; i < StartingCards.size() && isWin == false ;i++)isWin = StartingCards[i] == C->CardID;
				if (isWin == false && !WA_Admin)return "Not allowed card: " + Bro->J->GetSMJCard(C->CardID)->cardName;
			}


	iTimes[0] = getPlaytime();
	iTimes[1] = usedPower();
	iTimes[2] = iDeckLevel;

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event12(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "thirsty_journey_home.map")return "Wrong Map";
	//if (R->DifficultyID != 3)return "Wrong Difficulty";
	//if (R->FileVersion != 270)return "Wrong Client";
	//if (R->GameVersion != 400051)return "Wrong GameVersion";
	if (R->TestStriker())return "please do not abuse your power";

	bool isWin = false;
	for (auto A : R->ActionMatrix)if (A->Type == 4045 && A->AdditionalInfo == "4;bren_escort;1;")isWin = true;
	if (!isWin)return "Was not a win";

	iTimes[0] = Bro->L_getEEE_Now();
	iTimes[1] = getPlaytime();
	iTimes[2] = R->DifficultyID;
	
	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event13(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "battle_of_tactics_9.map")return "Wrong Map";
	if (R->DifficultyID != 2 && !WA_Admin)return "Wrong Difficulty";
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";	
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";

	unsigned int iUnits = 0;
	unsigned int iSpells = 0;
	bool isWin = false;
	for (auto A : R->ActionMatrix)
	{
		if (A->Type == 4045 && A->AdditionalInfo == "4;12301_03_01_KillBlight;1;")isWin = true;
		if (A->Type == 4009 || A->Type == 4044) iUnits++;
		if (A->Type == 4010 || A->Type == 4011) iSpells++;
	}
	if (!isWin)return "Was not a win";

	iTimes[0] = getPlaytime();
	iTimes[1] = iSpells;
	iTimes[2] = iUnits;

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event14(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "battle_of_tactics_10.map")return "Wrong Map";
	if (R->PlayModeID != 2)return "Not PvP";
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";

	bool isWin = false;
	for (auto A : R->ActionMatrix)if (A->Type == 4045 && A->AdditionalInfo == "4;20002_03_01_kill_terra;1;")isWin = true;
	if (!isWin)return "Was not a win";

	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event16(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "battle_of_tactics_10.map")return "Wrong Map";
	if (R->PlayModeID != 2)return "Not PvP";
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";

	bool isWin = false;
	for (auto A : R->ActionMatrix)if (A->Type == 4045 && A->AdditionalInfo == "4;20002_03_01_kill_terra;1;")isWin = true;
	if (!isWin)return "Was not a win";

	for each (Player * P in Players)if (P->Type == 1)for each (Card * C in P->Deck)
	{
		if (C->count <= 0 || C->CardID == 4051) continue;

		isWin = false;
		for (unsigned int i = 0; i < FreePvPCards.size() && isWin == false; i++)isWin = FreePvPCards[i] == C->CardID;
		if (isWin == false && !WA_Admin)return "Not a Free PvP card: " + Bro->J->GetSMJCard(C->CardID)->cardName;
	}

	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event15(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "the canyon.map")return "Wrong Map";
	//if (R->DifficultyID != 3 && !WA_Admin)return "Wrong Difficulty";
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";

	//iTimes[0]          //Play time
	//iTimes[1]          //Dif
	//iTimes[2]          //Crystals
	// 
	//iTimes[3]          // Start Wave1
	//iTimes[4]          // Start Wave2
	//iTimes[5]          // Start Wave3
	//iTimes[6]          // Start Wave4
	//iTimes[7]          // Crystal 1
	//iTimes[8]          // Crystal 2
	//iTimes[9]          // Crystal 3
	//iTimes[10]         // Crystal 4
	//iTimes[11]         // End Wave 1
	//iTimes[12]         // End Wave 2
	//iTimes[13]         // End Wave 3
	//iTimes[14]         // End Wave 4
	// 
	//iTimes[15]         // Crystal Time Ges


	for (auto A : R->ActionMatrix)
	{
		//Crystal Check
		if (A->Type == 4045 && A->AdditionalInfo == "4;Crystal_1_clear;1;" && iTimes[11] == 0)iTimes[7] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;Crystal_2_clear;1;" && iTimes[12] == 0)iTimes[8] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;Crystal_3_clear;1;" && iTimes[13] == 0)iTimes[9] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;Crystal_4_clear;1;" && iTimes[14] == 0)iTimes[10] = A->Time;

		if (A->Type == 4045 && A->AdditionalInfo == "4;Wave_1_clear;1;")iTimes[11] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;Wave_2_clear;1;")iTimes[12] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;Wave_3_clear;1;")iTimes[13] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;Wave_4_clear;1;")iTimes[14] = A->Time;

	}
	if (iTimes[14] == 0 )return "Was not a win";

	iTimes[3] = 100        +  300;
	iTimes[4] = iTimes[11] +  600;
	iTimes[5] = iTimes[12] +  900;
	iTimes[6] = iTimes[13] + 1200;

	iTimes[0] = getPlaytime();
	iTimes[1] = R->DifficultyID;
	if (iTimes[7] != 0)
	{
		iTimes[2]++;
		iTimes[15] += iTimes[7] - iTimes[3];
	}
	if (iTimes[8]  != 0)
	{
		iTimes[2]++;
		iTimes[15] += iTimes[8] - iTimes[4];
	}
	if (iTimes[9]  != 0)
	{
		iTimes[2]++;
		iTimes[15] += iTimes[9] - iTimes[5];
	}
	if (iTimes[10] != 0)
	{
		iTimes[2]++;
		iTimes[15] += iTimes[10] - iTimes[6];
	}

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event17(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "20003_pve_01p_heart_of_trouble.map")return "Wrong Map";
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";

	bool isWin = false;
	for (auto A : R->ActionMatrix)
	{
		if (A->Type == 4007 && A->AdditionalInfo == "1049")isWin = true;
		if (A->Type == 4007 && A->AdditionalInfo == "1044")iTimes[2] = A->Time; //Red
		if (A->Type == 4007 && A->AdditionalInfo == "1047")iTimes[3] = A->Time; //Black
		if (A->Type == 4007 && A->AdditionalInfo == "1048")iTimes[4] = A->Time; //Yellow
	}
	if (!isWin)return "Was not a win";

	iTimes[0] = getPlaytime();
	iTimes[1] = R->DifficultyID;

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event18(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "team.map")return "Wrong Map";
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";

	bool isWin = false;
	for (auto A : R->ActionMatrix)if (A->Type == 4045 && A->AdditionalInfo == "4;11104_01_05DestroyTraininglineSourcecampX;1;")isWin = true;
	if (!isWin)return "Was not a win";

	unsigned int iPlayerCount    = 0;
	unsigned long iMinPower = 99999999;
	unsigned long iMaxPower = 0;
	for (unsigned int i = 0; i < R->PlayerMatrix.size(); i++)
	{
		if (R->PlayerMatrix[i]->Type != 1) continue;

		iTimes[3 + iPlayerCount] = usedPower(R->PlayerMatrix[i]->PlayerID);
		iMaxPower = max(iMaxPower, iTimes[3 + iPlayerCount]);
		iMinPower = min(iMinPower, iTimes[3 + iPlayerCount]);
		iPlayerCount++;
	}
	if (iPlayerCount == 4)iTimes[2] = iMaxPower - iMinPower;

	iTimes[0] = getPlaytime();
	iTimes[1] = R->DifficultyID;
	
	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event19(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "battle_of_tactics_11.map")return "Wrong Map";
	if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";
	if (!Check_MIS_WIN() && !WA_Admin)return "Was not a win";

	for (auto A : R->ActionMatrix)
	{
		if (A->Type == 4009)iTimes[2]++; //Unit		
		if (A->Type == 4012)iTimes[3]++; //Building
		if (A->Type == 4010 || A->Type == 4011)iTimes[4]++; //Spell
	}

	iTimes[0] = getPlaytime();
	iTimes[1] = R->DifficultyID;

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event21(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "randommap/GeneratedMap.map")return "Wrong Map";
	if (R->MapID != 103)return "Wrong Map";
	if (R->DifficultyID != 10 && !WA_Admin)return "Wrong Difficulty";
	if (R->Seed != 3992172457 && !WA_Admin)return "Not Map Of The Season";
	if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";
	if (!Check_WIN("4;RvERandomMapsGoal1;1;") && !WA_Admin)return "Was not a win";

	unsigned int Factions[4];

	for each (Player * P in Players)if (P->Type == 1)
	{
		//reset Array
		for (unsigned int i = 0; i < 4; i++)Factions[i] = 0;

		for each (Card * C in P->Deck)
		{
			if (C->count <= 0 || C->CardID == 4051) continue;
			
			switch (int(Bro->J->GetSMJCard(C->CardID)->color))
			{
			case 0:
			case 1:
			case 2:
			case 3:
				Factions[int(Bro->J->GetSMJCard(C->CardID)->color)]++;
				break;
			default:
				return "Card not allowed " + Bro->J->GetSMJCard(C->CardID)->cardName;
			}
		}

		if (Factions[0] > 0 && Factions[1] == 0 && Factions[2] == 0 && Factions[3] == 0)iTimes[1] = usedPower(P->PlayerID);
		else if (Factions[0] == 0 && Factions[1] > 0 && Factions[2] == 0 && Factions[3] == 0)iTimes[2] = usedPower(P->PlayerID);
		else if (Factions[0] == 0 && Factions[1] == 0 && Factions[2] > 0 && Factions[3] == 0)iTimes[3] = usedPower(P->PlayerID);
		else if (Factions[0] == 0 && Factions[1] == 0 && Factions[2] == 0 && Factions[3] > 0)iTimes[4] = usedPower(P->PlayerID);
		else return "More Colours has been used " + P->Name;
	}
	
	if (iTimes[1] == 0 || iTimes[2] == 0 || iTimes[3] == 0 || iTimes[4] == 0)return "Not All Colours Used";

	for each (auto AS in ActionSums) if (AS->ActionID == 4006 && AS->iCount != 4)return "Not All Gold Chests Were Opend";

	iTimes[0] = getPlaytime();	

	MISE;
	return "";
}


std::string WEB_Analyser::Kalk_Event1(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "11203_PvE_02p_NightmareShard.map")return "Wrong Map";
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->GameVersion >= 400044)if (!Check_WIN("4;11203_01_03DestroyCamps;1;"))return "No Win";
	if (R->DifficultyID != 2 && !WA_Admin)return "Wrong Difficulty";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";

	if (ActivePlayers().size() != 1)return "not Solo";
	for each (Player * P in Players)if (P->Type == 1)for each (Card * C in P->Deck)
	{
		if ((C->count > 0 && C->CardID == 968) //Enlightenment
			|| (C->count > 0 && C->CardID == 1589)) //Amii Monument
			return "Banned Card";
	}
	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event4(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "11104_PvE_01p_BehindEnemyLines.map")return "Wrong Map";
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->GameVersion >= 400044)if (!Check_WIN("4;11104_01_05DestroyTraininglineSourcecamp;1;"))return "No Win";
	if (R->DifficultyID != 2 && !WA_Admin)return "Wrong Difficulty";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";

	for each (Player * P in Players)if (P->Type == 1)for each (Card * C in P->Deck)
	{
		if ((C->count > 0 && C->CardID == 968) //Enlightenment
			|| (C->count > 0 && C->CardID == 1589)) //Amii Monument
			return "Banned Card";
	}
	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event6(unsigned long iTimes[RankRowStamps])
{
	MISS;
	SMJCard* JJ;
	int LastColour = - 1;

	if (!R->OK)return "No Replay";
	if (R->MapName != "12102_PvE_01p_Ocean.map")return "Wrong Map";
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->GameVersion >= 400044)if (!Check_WIN("4;12102_01_10Blight;0;"))return "No Win";
	if (R->DifficultyID != 2 && !WA_Admin)return "Wrong Difficulty";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";

	for each (Player * P in Players)if (P->Type == 1)for each (Card * C in P->Deck)
	{
		if (C->count = 0)continue;
		JJ = Bro->J->GetSMJCard(C->CardID);

		if (JJ->color != 0
			&& JJ->color != 1
			&& JJ->color != 2
			&& JJ->color != 3
			&& JJ->color != -1) return "No Hybrit";

		if (LastColour >= 0 && 
			JJ->color >= 0 &&
			LastColour != JJ->color) return "not Mono";
		LastColour = JJ->color;

		if ((C->count > 0 && C->CardID == 968) //Enlightenment
			|| (C->count > 0 && C->CardID == 1589)) //Amii Monument
			return "Banned Card";
	}
	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

void WEB_Analyser::AddPlayers9()
{
	MISS;
	bool skip;
	SMJCard *cTemp;
	for (auto P : Players)
	{
		if (P->Type != 1)continue;

		skip = false;
		for (auto A : R->ActionMatrix)if (A->Type == 4002 && A->PlayerID == P->PlayerID)skip = true;
		if (skip)continue;

		unsigned long iTimes[RankRowStamps] = { 0 };
		bool bUVCheck = true;
		bool bIJCheck = true;
		for (auto C : P->Deck)
		{
			if (C->count > 0)
			{

				cTemp = Bro->J->GetSMJCard(C->CardID);
				if(cTemp->color == 0 //FIre
					//|| cTemp->color == 1 // Shadow
					|| cTemp->color == 2 //Nature
					|| cTemp->color == 3 //Frost
					|| cTemp->color == 4 //Bandid
					|| cTemp->color == 5 //SK
					|| cTemp->color == 6 //TW
					|| cTemp->color == 7 //LS
					//|| cTemp->color == 8 //Amii
					|| cTemp->color == 9 //FF
					|| cTemp->color == -1 //Neutal
					)bUVCheck = false;

				if (cTemp->color == 0 //FIre
					|| cTemp->color == 1 // Shadow
					//|| cTemp->color == 2 //Nature
					|| cTemp->color == 3 //Frost
					|| cTemp->color == 4 //Bandid
					|| cTemp->color == 5 //SK
					|| cTemp->color == 6 //TW
					|| cTemp->color == 7 //LS
					//|| cTemp->color == 8 //Amii
					|| cTemp->color == 9 //FF
					|| cTemp->color == -1 //Neutal
					)bIJCheck = false;
			}
		}

		if (R->MapName == "20001_pve_02p_unexpected_visitors.map" && R->DifficultyID >= 2)iTimes[0] = 1;		
		if (R->MapName == "20001_pve_02p_unexpected_visitors.map" && R->DifficultyID >= 3)iTimes[1] = 1;
		if (R->MapName == "20001_pve_02p_unexpected_visitors.map" && bUVCheck)iTimes[2] = 1;

		if (R->MapName == "20002_pve_02p_into_the_jungle.map" && R->DifficultyID >= 2)iTimes[3] = 1;
		if (R->MapName == "20002_pve_02p_into_the_jungle.map" && R->DifficultyID >= 3)iTimes[4] = 1;
		if (R->MapName == "20002_pve_02p_into_the_jungle.map" && bIJCheck)iTimes[5] = 1;

		Bro->A_AddPlayer(101, P->Name, P->PlayerID, iTimes);		
	}
	MISE;
}

std::string WEB_Analyser::Kalk_Event22(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "pve_02p_crusade_plus.map")return "Wrong Map";
	if (R->MapID != 107)return "Wrong Map";
	//if (R->Seed != 1015195023 && !WA_Admin)return "Wrong Map";
	//if (R->DifficultyID != 3 && !WA_Admin)return "Wrong Difficulty";
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";
	if (!Check_MIS_WIN() && !WA_Admin)return "Was not a win";

	iTimes[2] = 1;
	iTimes[3] = 0;
	iTimes[4] = 1;


	for (auto A : R->ActionMatrix)
	{
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_CLEAR_A;0;")iTimes[5] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_CLEAR_B;0;")iTimes[6] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_CLEAR_C;0;")iTimes[7] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_CLEAR_D;0;")iTimes[8] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_CLEAR_E;0;")iTimes[9] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_CLEAR_F;0;")iTimes[10] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_REACH_ROGAN;0;")iTimes[11] = A->Time;
	}

	if (iTimes[5] != 0)iTimes[1] += 25;
	if (iTimes[6] != 0)iTimes[1] += 50;
	if (iTimes[7] != 0)iTimes[1] += 50;
	if (iTimes[8] != 0)iTimes[1] += 25;
	if (iTimes[9] != 0)iTimes[1] += 50;
	if (iTimes[10] != 0)iTimes[1] += 50;
	if (iTimes[11] != 0)iTimes[1] += 15;

	iTimes[1] += R->Playtime / 10 / 60;

	if (iTimes[1] == 0)return "you have zero points";

	if (Check_MIS_WIN())
	{
		iTimes[1] = 1000;
		if (Check_WIN("4;MIS_ROGAN_DMG;0;"))iTimes[2] = 0;
		if (Check_WIN("4;MIS_POWER;0;"))iTimes[3] = 1; // WELLS
		if (Check_WIN("4;MIS_BASE_UNITS;0;"))iTimes[4] = 0; // Save Base
	}
	else
	{
		iTimes[2] = 0;
		iTimes[3] = 0;
		iTimes[4] = 0;
	}



	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event23(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "battle_of_tactics_12.map")return "Wrong Map";
	if (R->MapID != 107)return "Wrong Map";
	//if (R->Seed != 1015195023 && !WA_Admin)return "Wrong Map";	
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";
	if (!Check_WIN("4;11204_01_13HoldTheNightmareShard;0;") && !WA_Admin)return "Was not a win";


	iTimes[1] = R->DifficultyID;
	iTimes[2] = R->Playtime;
	iTimes[5] = getSharedRank();
	

	for (auto A : R->ActionMatrix)
	{
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_KillTwilightRitualists;1;")iTimes[9] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_FireCrystal;1;")iTimes[10] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_FrostCrystal;1;")iTimes[11] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_NatureCrystal;1;")iTimes[12] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_ShadowCrystal;1;")iTimes[13] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_11204_01_05ActivateFireMonument;1;")iTimes[15] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_11204_01_06ActivateFrostMonument;1;")iTimes[16] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_11204_01_07ActivateNatureMonument;1;")iTimes[17] = A->Time;
		if (A->Type == 4045 && A->AdditionalInfo == "4;MIS_11204_01_08ActivateShadowMonument;1;")iTimes[18] = A->Time;
	}

	for each (Player * P in Players)if (P->Type == 1)for each (Card * C in P->Deck)
	{
		if (P->IDinGroup == 0)iTimes[3] += C->count;
		if (P->IDinGroup == 1)iTimes[4] += C->count;
	}


	iTimes[0] = 0
		+ iTimes[10]
		+ iTimes[11]
		+ iTimes[12]
		+ iTimes[13]
		+ iTimes[15]
		+ iTimes[16]
		+ iTimes[17]
		+ iTimes[18];

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_Event24(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	if (R->MapName != "atraos.map")return "Wrong Map";
	if (R->DifficultyID != 3 && !WA_Admin)return "Wrong Difficulty";
	if (R->MapID != 106)return "Wrong Map";
	//if (R->Seed != 3653814024 && !WA_Admin)return "Wrong Map";
	//if (R->FileVersion != Bro->L->iSRFileVersion && !WA_Admin)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion && !WA_Admin)return "Wrong GameVersion";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";
	
	//if (!Check_WIN("4;RvERandomMapsGoal1;1;") && !WA_Admin)return "Was not a win";

	unsigned int iCards[5] = { 0 };

	for (auto P : Players)if(P->Type == 1)for (auto C : P->Deck)
	{
		if (C->count == 0) continue;			
		if (C->count > 1) return "A card was used more then once";
		iCards[Bro->J->GetSMJCard(C->CardID)->orbsTotal]++;
	}
	

	for (unsigned int i = 0; i < 5; i++)	
		if (iCards[i] > 5)return "More then 5 cards used in one tier";
	

	for (auto A : R->ActionMatrix)	
		if (A->Type == 4031)
		{
			iTimes[1] = atoi(A->AdditionalInfo.c_str());
			break;
		}

	iTimes[0] = R->Playtime;

	MISE;
	return "";
}

std::string WEB_Analyser::GetDifficultyName()
{
	return GetDifficultyName(R->DifficultyID, R->PlayModeID);
}

std::string WEB_Analyser::GetDifficultyName(unsigned int iDifficulty, unsigned int iPlayMode)
{	
	switch (iPlayMode)
	{
	case 1:
		switch (iDifficulty)
		{
		case 1: return "Std";			
		case 2: return "Adv";			
		case 3:	return "Exp";
		case 5:	return "Std";
		case 6:	return "Std+";
		case 7:	return "Std++";
		case 8:	return "Adv";
		case 9:	return "Adv+";
		case 10:return "Adv++";
		case 11:return "Exp";
		case 12:return "Exp+";	
		default: return "??? -> " + std::to_string(iDifficulty);
		}
	case 2:
		return " - ";
	}

	return "unknow";
}

std::string WEB_Analyser::GetPlayModeName()
{
	switch (R->PlayModeID)
	{
	case 1: return "PvE";
	case 2: return "PvP";
	}
	return "unknow";
}

std::vector<unsigned long long> WEB_Analyser::ActivePlayers()
{
	MISS;

	std::vector<unsigned long long> vReturn;
	bool skip;

	for (auto P : Players)
	{
		if (P->Type != 1)continue;

		skip = false;
		for (auto A : R->ActionMatrix)if (A->Type == 4002 && A->PlayerID == P->PlayerID)skip = true;
		if (skip)continue;

		vReturn.push_back(P->PlayerID);
	}
	MISE;
	return vReturn;
}

int WEB_Analyser::getSharedRank()
{
	MISS;
	int iRank = 0;
	unsigned int iPlayers = 0;

	for (auto P : Players)
	{
		if (P->Type != 1)continue;
		iPlayers++;
		iRank += Bro->PlayerEXP[P->PlayerID].iPvE_EXP;
	}

	MISE;
	return iRank / iPlayers;
}

std::string WEB_Analyser::Kalk_CCC2(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "ccc - the besieged forge.map")return "Wrong Map";
	if (R->GameVersion >= 400044)if (!Check_WIN("4;DefeatTheirLeader;1;"))return "No Win";
	if (R->DifficultyID != 2)return "Wrong Difficulty";	
	if (R->TestStriker())return "please do not abuse your power";

	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_CCC4(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "12101_PvE_01p_Mo.map")return "Wrong Map";
	if (R->GameVersion >= 400044)if (!Check_WIN("4;12101_03_04_DestroyRavens;1;"))return "No Win";
	if (R->DifficultyID != 3)return "Wrong Difficulty";
	if (R->TestStriker())return "please do not abuse your power";

	unsigned int iCards = 0;
	unsigned int iPoints= 0;
	for(auto P : R->PlayerMatrix)
		for (auto C : P->Deck)
		{			
			iPoints += Bro->J->GetSMJCard(C->CardID)->rarity + 1;
			//MISD(std::to_string(C->CardID) + " # " + std::to_string(iPoints));
			iCards++;
			if (iCards > 15)return "More then 15 cards";
		}

	iTimes[0] = getPlaytime();
	iTimes[1] = iPoints;

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_CCC5(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "pve_oracle_ccc.map")return "Wrong Map";
	if (R->GameVersion >= 400044)if (!Check_WIN("4;12103_03_03_KillUmbabwe;1;"))return "No Win";
	if (R->DifficultyID != 3)return "Wrong Difficulty";
	if (R->TestStriker())return "please do not abuse your power";

	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_CCC6(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "pve_introduction_ccc_6.map")return "Wrong Map";
	if (R->GameVersion >= 400044)if (!Check_WIN("4;CCC06_06_01DefeatBoss;1;"))return "No Win"; /////////////////////////////////////////////
	if (R->DifficultyID != 1)return "Wrong Difficulty";
	if (R->TestStriker())return "please do not abuse your power";

	for (auto P : R->PlayerMatrix)
		for (auto C : P->Deck)		
			if (C->CardID != 303 &&
				C->CardID != 305 &&
				C->CardID != 345 &&
				C->CardID != 442 &&
				C->CardID != 816 &&
				C->CardID != 421 &&
				C->CardID != 407)return "Not alowed Card: " + std::to_string(C->CardID);
		

	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_CCC10(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "11200_pve_02p_crusade.map")return "Wrong Map";
	if (R->GameVersion >= 400044)if (!Check_WIN("4;11200_01_02DefendMagnus;1;"))return "No Win"; /////////////////////////////////////////////
	if (R->DifficultyID != 3)return "Wrong Difficulty";
	if (R->TestStriker())return "please do not abuse your power";

	unsigned int Ash = 0;
	unsigned int Mag = 0;
	for (auto P : R->PlayerMatrix)
		for (auto C : P->Deck)
		{
			if (C->CardID != 819 &&
				C->CardID != 379 &&
				C->CardID != 408)return "Not alowed Card: " + std::to_string(C->CardID);
			if (C->CardID == 819 && C->count > 0)Mag++;
			if (C->CardID == 408 && C->count > 0)Ash++;
		}

	if (Ash != 0 && Mag != 0)return "Only one of the two cards";

	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_BOT01(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "11105_PvE_01p_EncountersWithTwilight.map")return "Wrong Map";
	if (R->GameVersion >= 400044)if (!Check_WIN("4;11105_02_03EndBoss;1;"))return "No Win";
	if (R->DifficultyID != 3)return "Wrong Difficulty";
	if (R->TestStriker())return "please do not abuse your power";

	unsigned int iPoints = 0;
	for (auto A : R->ActionMatrix)
		if (A->Type != 4045)iPoints++;
		
	iTimes[1] = iPoints;
	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_BOT02(unsigned long iTimes[RankRowStamps])
{
	MISS;

	SMJCard* SM;

	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "11104_PvE_01p_BehindEnemyLines.map")return "Wrong Map";
	if (R->GameVersion >= 400044)if (!Check_WIN("4;11104_01_05DestroyTraininglineSourcecamp;1;"))return "No Win";
	if (R->DifficultyID != 2)return "Wrong Difficulty";
	if (R->TestStriker())return "please do not abuse your power";

	unsigned int iTier[5] = { 0 };
	unsigned int iTyp[3] = { 0 };
	unsigned int iColor[10] = { 0 };

	unsigned int iPlayed = 0;

	//for (auto P : R->PlayerMatrix)
		//for (auto C : P->Deck)
	
		for (auto C : Players[0]->Deck)
		{
			//MISD(std::to_string(C->CardID) + " # " + std::to_string(C->count));

			if (C->count > 0) iPlayed++;
			else continue;

			SM = Bro->J->GetSMJCard(C->CardID);
			iTier[SM->orbsTotal]++;
			iTyp[SM->type]++;
			if (SM->color >= 0)iColor[SM->color]++;

			//MISD(std::to_string(C->CardID) + " # " + std::to_string(SM->orbsTotal));
		}
	

	if (iPlayed != 16)return "Play all 16 Cards " + std::to_string(iPlayed);

	if (iTier[1] != 4 ||
		iTier[2] != 4 ||
		iTier[3] != 4 ||
		iTier[4] != 4) return "4 Cards per Tier";

	if (!(iTyp[0] >= 5 && iTyp[0] <= 6 &&
		iTyp[1] >= 5 && iTyp[1] <= 6 &&
		iTyp[2] >= 5 && iTyp[2] <= 6))return "5 + 1 wild per Type";

	if (iColor[0] == 4 &&
		iColor[1] == 4 &&
		iColor[2] == 4 &&
		iColor[3] == 4) iTimes[1] = 1;

	if (iColor[0] == 2 &&
		iColor[1] == 2 &&
		iColor[2] == 2 &&
		iColor[3] == 2 &&
		iColor[4] == 2 &&
		iColor[5] == 2 &&
		iColor[6] == 2 &&
		iColor[7] == 2) iTimes[1] = 2;

	if (iTimes[1] == 0)return "Colour error";

	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_BOT03(unsigned long iTimes[RankRowStamps])
{
	MISS;
	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "11101_PvE_01p_TugOfWar.map")return "Wrong Map";
	//if (R->GameVersion >= 400044)if (!Check_WIN("4;11105_02_03EndBoss;1;"))return "No Win";
	if (R->DifficultyID != 1)return "Wrong Difficulty";
	if (R->TestStriker())return "please do not abuse your power";

	bool win = false;
	for (auto A : R->ActionMatrix)if (A->Type == 4007 && A->AdditionalInfo == "459")win = true;
	if(!win)return "No Win";

	//Fix first Well
	for (unsigned int i = 0; i < R->ActionMatrix.size(); i++)
	{
		if (R->ActionMatrix[i]->Type != 4031)continue;
		R->ActionMatrix[i]->AdditionalInfo = R->ActionMatrix[i]->AdditionalInfo + ";4555";
		break;
	}

	//Add Starting wells
	Action* Action_TEMP;
	for (unsigned int i = 0; i < 3; i++)
	{
		Action_TEMP = new Action;
		Action_TEMP->Time = 0;
		Action_TEMP->Type = 4030;
		//Action_TEMP->ActionPlayer = R->PlayerMatrix[Player]->ActionPlayer;
		Action_TEMP->AdditionalInfo = std::to_string(4550 + i);
		R->ActionMatrix.insert(R->ActionMatrix.begin(), Action_TEMP);
	}

	unsigned int maxOrb = 0;
	unsigned int maxWell = 0;
	
	std::vector<unsigned int> iOrbs;
	std::vector<unsigned int> iWells;

	unsigned int iTime = 0;
	for (auto A : R->ActionMatrix)
	{
		if (A->Type != 4030 && A->Type != 4031)continue;

		if (A->Type == 4031)iOrbs.push_back(atoi(entry(A->AdditionalInfo, 1).c_str()));		
		if (A->Type == 4030)iWells.push_back(atoi(A->AdditionalInfo.c_str()));

		std::sort(iOrbs.begin(), iOrbs.end());
		std::sort(iWells.begin(), iWells.end());
		iOrbs.erase(std::unique(iOrbs.begin(), iOrbs.end()), iOrbs.end());
		iWells.erase(std::unique(iWells.begin(), iWells.end()), iWells.end());

		if (iOrbs.size() > maxOrb)iTime = A->Time;
		if (iWells.size() > maxWell)iTime = A->Time;

		maxOrb = iOrbs.size();
		maxWell = iWells.size();

	}
	
	MISD(maxWell);
	if (maxOrb != 4) return "not all Orbs";
	if (maxWell != 20) return "not all Wells";

	iTimes[0] = iTime;

	MISE;
	return "";
}


std::string WEB_Analyser::Kalk_BOT04(unsigned long iTimes[RankRowStamps])
{
	MISS;

	SMJCard* SM;
	unsigned int iCount;

	std::vector<std::string> SimpelName;

	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "battle_of_tactics_4.map")return "Wrong Map";
	if (R->GameVersion >= 400044)if (!Check_WIN("4;11103_01_04Lightning;1;"))return "No Win";
	if (R->DifficultyID != 2)return "Wrong Difficulty";
	if (R->TestStriker())return "please do not abuse your power";

	MISD(Players[0]->Name);
	for (auto C : Players[0]->Deck)
	{
		//Only Played Cards
		if (C->count <= 0) continue;

		iCount = 0;
		//Def. Count has TW Switch, so new calc
		for (unsigned int j = 0; j < R->ActionMatrix.size(); j++)
		{
			if (R->ActionMatrix[j]->PlayerID != Players[0]->PlayerID)continue;
			if (R->ActionMatrix[j]->Card != C->CardID)continue;
			if (R->ActionMatrix[j]->Type != 4012 //Building
				&& R->ActionMatrix[j]->Type != 4011 //Spell 2
				&& R->ActionMatrix[j]->Type != 4010 //Spell 1
				&& R->ActionMatrix[j]->Type != 4009 //Unit
				)continue;

			iCount++;
		}

		if (iCount > 1)return "Card Played more then once";

		SM = Bro->J->GetSMJCard(C->CardID);
		if (SM->color != 6)return "A non TW Card has been played";
		if (SM->movementType == 1)return "No Flyers";
		
		for (auto CC : SimpelName)if (CC == SM->cardNameSimple) return "only one affinity allowed";
		SimpelName.push_back(SM->cardNameSimple);
	}
		

	iTimes[0] = getPlaytime();

	MISE;
	return "";
}

std::string WEB_Analyser::Kalk_BOT06(unsigned long iTimes[RankRowStamps])
{
	MISS;

	SMJCard* SM;
	unsigned int iCount;

	std::vector<std::string> SimpelName;

	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "battle_of_tactics_6.map" &&
		R->MapName != "bot6.map")return "Wrong Map";
	if (!Check_WIN("4;CrystalWhite;1;"))return "No Win";
	if (!Check_WIN("4;CrystalRed;1;"))return "No Win";
	if (!Check_WIN("4;CrystalMagenta;1;"))return "No Win";
	if (!Check_WIN("4;CrystalYellow;1;"))return "No Win";
	if (!Check_WIN("4;CrystalGreen;1;"))return "No Win";
	if (!Check_WIN("4;CrystalBlack;1;"))return "No Win";
	if (!Check_WIN("4;CrystalCyan;1;"))return "No Win";
	if (!Check_WIN("4;CrystalBlue;1;"))return "No Win";
	if (R->DifficultyID != 1)return "Wrong Difficulty";
	if (R->TestStriker())return "please do not abuse your power";

	MISD(Players[0]->Name);
	for (auto C : Players[0]->Deck)
	{
		if (C->count <= 0) continue;
		if (Bro->J->GetSMJCard(C->CardID)->color == -1)return "no colourles cards";
	}

	iTimes[0] = getPlaytime();

	MISE;
	return "";
}


std::string WEB_Analyser::Kalk_Bounty01(unsigned long iTimes[RankRowStamps])
{
	MISS;

	std::vector<unsigned short> cards;

	if (!R->OK)return "No Replay";
	//if (R->FileVersion != Bro->L->iSRFileVersion)return "Wrong Client";
	//if (R->GameVersion != Bro->L->iSRGameVersion)return "Wrong GameVersion";
	if (R->MapName != "soultreebounty.map")return "Wrong Map";
	if (R->DifficultyID != 3)return "Wrong Difficulty";
	if (!Check_MIS_WIN())return "Was not a win";
	if (R->TestStriker() && !WA_Admin)return "please do not abuse your power";

	for (auto A : R->ActionMatrix)
	{
		if (A->Type == 4009 ||
			A->Type == 4010 ||
			A->Type == 4011 ||
			A->Type == 4012)cards.push_back(A->Card);
	}

	std::sort(cards.begin(), cards.end());
	cards.erase(std::unique(cards.begin(), cards.end()), cards.end());

	if(cards.size() >2)return "More then 2 cards";
	for(auto C : cards)if(Bro->J->GetSMJCard(C)->orbsTotal > 2)return "Only Tier 1 or Tier 2 Cards";
	
	if (cards.size() > 0)iTimes[0] = Bro->J->PromoToNormal(cards[0]);
	if (cards.size() > 1)iTimes[1] = Bro->J->PromoToNormal(cards[1]);
	iTimes[2] = getPlaytime();
	iTimes[3] = getPMVPlayerID();

	MISE;
	return "";
}

#endif

#if defined BrokerLotto
Lotto_Player *WEB_Analyser::getLottoPlayer()
{
	MISS;
	
	if (!R->OK)
	{
		MISEA("No replay");
		return new Lotto_Player();
	}

	Lotto_Player *lpReturn = new Lotto_Player(
		std::to_string(R->PMVPlayerID),
		GetPlayerName(R->PMVPlayerID),
		std::to_string(getReplayHash()),
		R->MapID);

	for (unsigned int i = 0; i < Players.size(); i++)
	{
		if (Players[i]->Type != 1)continue;
		if (Players[i]->PlayerID != getPMVPlayerID())continue;
		
		for each (Card* C in Players[i]->Deck)
		{
			lpReturn->vSimpleDeck.push_back(Bro->J->GetSMJCard(C->CardID)->cardNameSimple);
			lpReturn->vPoints.push_back(0);
		}
	}

	std::sort(lpReturn->vSimpleDeck.begin(), lpReturn->vSimpleDeck.end());
	lpReturn->vSimpleDeck.erase(std::unique(lpReturn->vSimpleDeck.begin(), lpReturn->vSimpleDeck.end()), lpReturn->vSimpleDeck.end());
	/*
	MISD(lpReturn.sPlayerID);
	MISD(lpReturn.sPlayerName);
	MISD(lpReturn.sGameID);
	MISD(lpReturn.iMapID);
	MISD(lpReturn.vSimpleDeck.size());
	*/
	MISE;
	return lpReturn;
}
#endif
#if defined BrokerKing
KingGame WEB_Analyser::KingData()
{
	MISS;
	bool Skip = false;

	KingGame Return;

	for (auto P : Players)
	{
		// Is not Human?
		if (P->Type != 1)continue;
		
		//PLayed Cards
		Skip = true;
		for (auto C : P->Deck)
			if (C->count > 0) Skip = false;
		if (Skip) continue;

		for(auto T : R->TeamMatrix)
			if (T->GroupID == P->GroupID)
			{
				if (T->Name == "TM_TEAM1")Return.PlayerName1 = GetPlayerName(P->PlayerID);
				if (T->Name == "TM_TEAM2")Return.PlayerName2 = GetPlayerName(P->PlayerID);
			}
	}

	if (Return.PlayerName1 == "" || Return.PlayerName2 == "")
		MISERROR("No Players Found");

	if (R->WinningTeam == "TM_TEAM1")Return.PlayerWinner = Return.PlayerName1;
	if (R->WinningTeam == "TM_TEAM2")Return.PlayerWinner = Return.PlayerName2;

	Return.ReplayID = std::to_string(getReplayHashV2());

	MISE;
	return Return;
}
#endif