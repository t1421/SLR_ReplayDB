#define DF_Debug

#include "..\..\incl\Broker.h"
#include "..\..\incl\Utility.h"
#include "..\..\incl\CardBaseSMJ.h"
#include "..\..\incl\LOAD.h"
#include "..\..\incl\WEB_Draft\Draft_Game.h"
#include "..\..\incl\DataTypes.h"

#include <fstream>
#include <random>

#define CurrentDraftVersion 31

bool compareCardColour(const std::unique_ptr<SMJCard>& a, const std::unique_ptr<SMJCard>& b) {
	if (a->color == b->color) return a->cardId < b->cardId;
	else return a->color < b->color;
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
		sName = Bro->L->sTOME_SAVE_PATH + sGameID;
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
			if (INI_Value_Check(line, "AmountBoostersForPlayers"))iAmountBoostersForPlayers = atoi(line.c_str());

			//Player
			if (INI_Value_Check(line, "P"))
			{
				vPlayer.push_back(new Player(atoi(entry(line, 0).c_str()), entry(line, 1)));				
			}

			//Booster
			/*
			if (INI_Value_Check(line, "B"))
			{
				iCountSemi = 0;
				for (char character : line) 
					if (character == ';') 
						iCountSemi++;			
			}*/
			
			ifFile.clear();
		}
		ifFile.close();		
	}
	else
	{
		MISEA("No Game");
		return false;
	}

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

	iVersion = 0;
	bHasGame = false;

	sGameID = "";
	sAdminID = "";

	iAmountCardsFromBoosterForPlayer = 1;
	iAmountCardsFromBoosterBeforBurn = 8;
	iAmountBoostersForPlayers        = 0;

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
	std::string sName = Bro->L->sTOME_SAVE_PATH + sGameID;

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
		ofFile << "AmountBoostersForPlayers=" << iAmountBoostersForPlayers << "\n";
		
		for (unsigned int i = 0; i < vPlayer.size(); i++)
		{
			ofFile << "P=" << vPlayer[i]->PlayerID
				<< ";" << vPlayer[i]->Name << ";";			
		}

		//TO DO BOOSER
		//ofFile << "B=" << vPlayer[i]->PlayerID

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