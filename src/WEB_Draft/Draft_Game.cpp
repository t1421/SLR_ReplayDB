#define DF_Debug

#include "..\..\incl\Broker.h"
#include "..\..\incl\Utility.h"
#include "..\..\incl\CardBaseSMJ.h"
#include "..\..\incl\LOAD.h"
#include "..\..\incl\WEB_Draft\Draft_Game.h"
#include "..\..\incl\DataTypes.h"

#include <fstream>
#include <random>

#define CurrentDraftVersion 1

bool compareCardColour(const std::shared_ptr<SMJCard>& a, const std::shared_ptr<SMJCard>& b) {
	if (a->color == b->color) return a->orbsTotal < b->orbsTotal;
	else return a->color < b->color;
}
bool compareBooster(const Tome_Booster *a, const Tome_Booster *b) {
	unsigned int aa = 0, bb = 0;
	for (unsigned int i = 0; i < 8; i++)
	{
		if (a->vCards[i]->PlayerID == -1)aa++;
		if (b->vCards[i]->PlayerID == -1)bb++;
	}
	return aa > bb;
}

broker *(Draft_Game::Bro) = NULL;

Draft_Game::Draft_Game()
{
	MISS;
	Init();
	MISE;
}

Draft_Game::Draft_Game(std::string _sGameID)
{
	MISS;
	if (_sGameID == "NEW")bNewGame();
	else bLoadGame(_sGameID);
	MISE;
}

bool Draft_Game::bNewGame()
{
	MISS;

	Init();

	std::ifstream ifFile;
	std::string sName;

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> distr(100000, 999999 - 1);
	//iRandome = distr(gen);

	do
	{
		if (ifFile.good()) ifFile.close();
		sGameID = std::to_string(distr(gen));
		sName = Bro->L->sDRAFT_SAVE_PATH + sGameID;
		ifFile.open(sName.c_str(), std::ios::binary);
	} while (ifFile.good());

	sAdminID = std::to_string(distr(gen));

	bHasGame = true;
	bSaveGame();

	MISE;
	return true;
}

bool Draft_Game::bLoadGame(std::string _sGameID)
{
	MISS;
	std::string line;
	std::string sName = Bro->L->sDRAFT_SAVE_PATH + _sGameID;

	std::ifstream ifFile;
	ifFile.open(sName.c_str(), std::ios::binary);
	unsigned int iCountSemi;
	
	Init();
	iVersion = 0;

	if (ifFile.good())
	{
		MISD("good");
		bHasGame = true;

		BoostersSettings.clear(); // Use values from save

		while (getline(ifFile, line))
		{
			
			//line.erase(line.size() - 1);
			line.erase(line.size());
			//MISD(line);
			if (INI_Value_Check(line, "V"))iVersion = atoi(line.c_str());
			
			if (INI_Value_Check(line, "GameID"))sGameID = line.c_str();
			if (INI_Value_Check(line, "AdminID"))sAdminID = line.c_str();

			if (INI_Value_Check(line, "AmountCardsFromBoosterForPlayer"))iAmountCardsFromBoosterForPlayer = atoi(line.c_str());
			if (INI_Value_Check(line, "AmountCardsFromBoosterBeforBurn"))iAmountCardsFromBoosterBeforBurn = atoi(line.c_str());
			if (INI_Value_Check(line, "StartDraft"))bStartDraft = atoi(line.c_str());
			if (INI_Value_Check(line, "RestrictedMode"))bRestrictedMode = atoi(line.c_str());
			

			//Booster Settings
			if (INI_Value_Check(line, "BS"))			
				BoostersSettings.push_back(std::make_pair(entry(line, 0), atoi(entry(line, 1).c_str())));
			

			//Player
			if (INI_Value_Check(line, "P"))			
				vPlayer.push_back(new Player(atoi(entry(line, 0).c_str()), entry(line, 1)));							

			//Booster head
			if (INI_Value_Check(line, "B"))
				vBoosters.push_back(new Tome_Booster(entry(line, 0), atoi(entry(line, 1).c_str()), atoi(entry(line, 2).c_str()), atoi(entry(line, 3).c_str())));
			//Booster Cards
			if (INI_Value_Check(line, "BC"))
			{
				iCountSemi = 0;
				for (char character : line)
					if (character == ';')
						iCountSemi++;
				for (unsigned int i = 0; i < iCountSemi; i++)
					vBoosters[vBoosters.size() - 1]->vCards.push_back(std::make_unique<SMJCard>(*Bro->J->GetSMJCard(atoi(entry(line, i).c_str()))));
			}
			//Booster Cards Player
			if (INI_Value_Check(line, "BCP"))
			{
				iCountSemi = 0;
				for (char character : line)
					if (character == ';')
						iCountSemi++;
				for (unsigned int i = 0; i < iCountSemi; i++)
					vBoosters[vBoosters.size() - 1]->vCards[i]->PlayerID = atoi(entry(line, i).c_str());
			}

			ifFile.clear();
		}
		ifFile.close();		
	}
	else
	{
		MISEA("No Game");
		return false;
	}

	FixCardsOfPlayer();

	if (iVersion == 0)
	{
		Init();
		MISEA("No Version in File");
		return false;
	}

	// Version Converting
	if( iVersion < CurrentDraftVersion)
		switch (iVersion)
		{
			/*
		case 2:
			MISD("Convert to V2");	
			*/
		default:
			bSaveGame();
		}
	
	MISE;
	return true;
}


void Draft_Game::Init()
{
	MISS;

	iVersion = CurrentDraftVersion;
	bHasGame = false;

	sGameID = "";
	sAdminID = "";

	iAmountCardsFromBoosterForPlayer = 1;
	iAmountCardsFromBoosterBeforBurn = 8;
	bStartDraft = false;
	bRestrictedMode = false;
	iRestrictedCounter = 8;

	for (auto B : Bro->J->EnumBoosters)	
		BoostersSettings.push_back(std::make_pair(B.first,0)); 	

	vPlayer.clear();
	vBoosters.clear();
	MISE;
}



bool Draft_Game::bSaveGame()
{
	MISS;
	if (!bHasGame)
	{
		MISEA("No Game")
		return false;
	}
	std::string line;
	std::string sName = Bro->L->sDRAFT_SAVE_PATH + sGameID;

	std::ofstream ofFile;
	ofFile.open(sName.c_str(), std::ios::binary);

	if (ofFile.good())
	{
		MISD("good");
		ofFile << "V=" << iVersion<< "\n";

		ofFile << "GameID="<<sGameID << "\n";
		ofFile << "AdminID="<<sAdminID << "\n";

		ofFile << "AmountCardsFromBoosterForPlayer="<< iAmountCardsFromBoosterForPlayer << "\n";
		ofFile << "AmountCardsFromBoosterBeforBurn=" << iAmountCardsFromBoosterBeforBurn << "\n";
		ofFile << "StartDraft=" << bStartDraft << "\n";
		ofFile << "RestrictedMode=" << bRestrictedMode << "\n";
		
		
		for (auto B : BoostersSettings)
			ofFile << "BS=" << B.first << ";" << B.second << ";\n";

		for (auto P : vPlayer)
		{
			ofFile << "P=" << P->PlayerID << ";" << P->Name << ";\n";			
		}

		for (auto B: vBoosters)
		{
			ofFile << "B=" << B->sType << ";" << B->iLfdnr << ";" << B->FirstDraftPlayer << ";" << B->NextDraftPullPlayer <<"\n";
			ofFile << "BC=";
			for (auto C : B->vCards)ofFile << C->cardId << ";";
			ofFile << "\n";
			ofFile << "BCP=";
			for (auto C : B->vCards)ofFile << C->PlayerID << ";";
			ofFile << "\n";
		}

		ofFile.close();
	}
	
	MISE;
	return true;
}

bool Draft_Game::bCheckPlayer(std::string sPlayer)
{
	MISS;
	for (unsigned int i = 0; i < vPlayer.size(); i++)
		if (sPlayer == std::to_string(vPlayer[i]->PlayerID))
		{
			MISEA("true");
			return true;
		}
	MISEA("false");
	return false;
}

void Draft_Game::AddPlayer()
{
	MISS;

	unsigned long long iPlayerID;
	bool bFound;

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> distr(100000, 999999 - 1);

	do
	{
		bFound = false;
		iPlayerID = distr(gen);
		for (unsigned int i = 0; i < vPlayer.size(); i++)		
			if (iPlayerID == vPlayer[i]->PlayerID)bFound = true;
	} while (bFound);

	vPlayer.push_back(new Player(iPlayerID, "New Player"));

	MISE;
}


int Draft_Game::iGetPlayerIndex(unsigned long long iPlayerID)
{
	for (unsigned int PlayerIndex = 0; PlayerIndex < vPlayer.size(); PlayerIndex++)
		if (vPlayer[PlayerIndex]->PlayerID == iPlayerID)return PlayerIndex;
	return -1;
}

void Draft_Game::FixCardsOfPlayer()
{
	MISS;
	

	for (auto P : vPlayer)
	{
		P->Deck.clear();
		P->iToPicks = 0;
		P->iPicksDone = 0;
		P->iWaitingPicks = 0;
		for (auto B : vBoosters)
		{
			if (B->NextDraftPullPlayer == P->PlayerID)P->iToPicks++;
			for (auto C : B->vCards)
				if (C->PlayerID == P->PlayerID)
				{
					P->Deck.push_back(C);
					P->iPicksDone++;
				}			
		}
		P->iPicksDone = P->iPicksDone / iAmountCardsFromBoosterForPlayer;		
		P->iWaitingPicks = (vBoosters.size() / vPlayer.size() * iAmountCardsFromBoosterBeforBurn / iAmountCardsFromBoosterForPlayer)
			- P->iToPicks
			- P->iPicksDone;
		MISD("##############");
		MISD(P->PlayerID);
		MISD(P->iPicksDone);
		MISD(P->iToPicks);
		MISD(P->iWaitingPicks);
		std::sort(P->Deck.begin(), P->Deck.end(), compareCardColour);
	}
	UpdateRestrictedCounter();
	MISE;
}

bool Draft_Game::UpdateRestrictedCounter()
{
	MISS;
	unsigned int iRestrictedCounterNew = 0;
	for (auto B : vBoosters)iRestrictedCounterNew = max(iRestrictedCounterNew, B->toPick());
	if (iRestrictedCounter != iRestrictedCounterNew)
	{
		iRestrictedCounter = iRestrictedCounterNew;
		MISEA("Full Update");
		return true;
	}
	MISEA("No Change");
	return false;
}


int Draft_Game::Pull(long long PlayerID, Tome_Booster* TB, std::shared_ptr < SMJCard> BC)
{
	MISS;
	unsigned int iCards = 0;
	int refresh = 0;
	auto P = getPlayer(PlayerID);

	P->Deck.push_back(BC);
	BC->PlayerID = PlayerID;
	for (auto C : TB->vCards)
		if (C->PlayerID == PlayerID)iCards++;
		if (iCards % iAmountCardsFromBoosterForPlayer == 0)
			refresh = SetNextPlayerInBooster(TB);

	std::sort(P->Deck.begin(), P->Deck.end(), compareCardColour);

	auto PP = getPlayer(TB->NextDraftPullPlayer);
	// Update next player
	if (refresh >= 2 && PP != NULL)
	{
		PP->iToPicks++;
		PP->iWaitingPicks--;
		P->iPicksDone++;
		P->iToPicks--;
	}
	//Update own player
	if(refresh==1)
	{
		P->iPicksDone++;
		P->iToPicks--;
	}

	bSaveGame();
	MISE;
	return refresh;
}

int Draft_Game::SetNextPlayerInBooster(Tome_Booster* TB)
{
	MISS;
	unsigned int iCardsPulled = 0;
	for(auto C : TB->vCards)
	{
		if (C->PlayerID > 0)iCardsPulled++;
		if (iCardsPulled >= iAmountCardsFromBoosterBeforBurn)
		{
			TB->NextDraftPullPlayer = -1;
			MISEA("Last Pulled Card");
			return 1;
		}
	}
	for (unsigned int i = 0; i < vPlayer.size(); i++)
	{
		if (vPlayer[i]->PlayerID == TB->NextDraftPullPlayer)
		{
			TB->NextDraftPullPlayer = vPlayer[(i + 1) % vPlayer.size()]->PlayerID;
			MISEA("next Player");
			std::sort(vBoosters.begin(), vBoosters.end(), compareBooster);
			if(bRestrictedMode)if(UpdateRestrictedCounter())return 3;
			return 2;
		}
	}

	MISEA("?????????");
	return -1;
}


Player* Draft_Game::getPlayer(long long PlayerID)
{
	for (auto& P : vPlayer)
		if (P->PlayerID == PlayerID) return P;
	return nullptr;
}

std::string Draft_Game::RuleText()
{
	MISS;
	std::stringstream ssOUT;
	ssOUT << "Each player gets " << vBoosters.size() / vPlayer.size() << " Booster. ";
	ssOUT << "You pick " << iAmountCardsFromBoosterForPlayer << " cards before passing it on. ";
	ssOUT << "After " << iAmountCardsFromBoosterBeforBurn << " picks of a booster, it gets removed.";
	MISE;
	return ssOUT.str();
}