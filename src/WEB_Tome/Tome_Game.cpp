//#define DF_Debug

#include "..\..\incl\Broker.h"
#include "..\..\incl\Utility.h"
#include "..\..\incl\CardBaseSMJ.h"
#include "..\..\incl\LOAD.h"
#include "..\..\incl\WEB_Tome\Tome_Game.h"

#include "..\..\incl\DataTypes.h"

#include <fstream>
#include <random>

#define CurrentTOMEVersion 3

bool compareBoostersLfdnr(const Tome_Booster* a, const Tome_Booster* b) { return a->iLfdnr > b->iLfdnr; }
bool compareBoostersType(const Tome_Booster* a, const Tome_Booster* b) { return std::atoi(a->sType.c_str()) > std::atoi(b->sType.c_str()); }

bool compareCardColour(const std::unique_ptr<SMJCard>& a, const std::unique_ptr<SMJCard>& b) {
	if (a->color == b->color) return a->cardId < b->cardId;
	else return a->color < b->color;
}
bool compareCardRarity(const std::unique_ptr<SMJCard>& a, const std::unique_ptr<SMJCard>& b) {
	if (a->rarity == b->rarity) return a->cardId < b->cardId;
	else return a->rarity > b->rarity;
}
bool compareCardID(const std::unique_ptr<SMJCard>& a, const std::unique_ptr<SMJCard>& b) { return a->cardId < b->cardId; }


broker *(Tome_Game::Bro) = NULL;

Tome_Game::Tome_Game()
{
	MISS;
	Init();
	MISE;
}

Tome_Game::Tome_Game(std::string _sGameID)
{
	MISS;
	if (_sGameID == "NEW")bNewGame();
	else bLoadGame(_sGameID);
	MISE;
}

bool Tome_Game::bNewGame()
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

bool Tome_Game::bLoadGame(std::string _sGameID)
{
	MISS;
	std::string line;
	std::string sName = Bro->L->sTOME_SAVE_PATH + _sGameID;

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

			if (INI_Value_Check(line, "ShowGlobalBoosterProgress"))bShowGlobalBoosterProgress = atoi(line.c_str());

			if (INI_Value_Check(line, "TapShowPlayer"))bTapShowPlayer = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowPlayerBoosterOpen"))bTapShowPlayerBoosterOpen = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowPlayerBoosterMax"))bTapShowPlayerBoosterMax = atoi(line.c_str());

			if (INI_Value_Check(line, "TapShowBooster"))bTapShowBooster = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterUR"))bTapShowBoosterUR = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterR"))bTapShowBoosterR = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterUC"))bTapShowBoosterUC = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterC"))bTapShowBoosterC = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterBoosterType"))bTapShowBoosterBoosterType = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterOrder"))iTapShowBoosterOrder = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterBoosters"))bTapShowBoosterBoosters = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterRefroges"))bTapShowBoosterRefroges = atoi(line.c_str());

			if (INI_Value_Check(line, "TapShowCards"))bTapShowCards = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowCardsUR"))bTapShowCardsUR = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowCardsR"))bTapShowCardsR = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowCardsUC"))bTapShowCardsUC = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowCardsC"))bTapShowCardsC = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowCardsOrder"))iTapShowCardsOrder = atoi(line.c_str());

			if (INI_Value_Check(line, "TapShowBoosterPerPlayer"))bTapShowBoosterPerPlayer = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterPerPlayerUR"))bTapShowBoosterPerPlayerUR = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterPerPlayerR"))bTapShowBoosterPerPlayerR = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterPerPlayerUC"))bTapShowBoosterPerPlayerUC = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterPerPlayerC"))bTapShowBoosterPerPlayerC = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterPerPlayerBooster") && iVersion <= 2)bTapShowBoosterPerPlayerBoosterType = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterPerPlayerBoosterType"))bTapShowBoosterPerPlayerBoosterType = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterPerPlayerOrder"))iTapShowBoosterPerPlayerOrder = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterPerPlayerBoosters"))bTapShowBoosterPerPlayerBoosters = atoi(line.c_str());
			if (INI_Value_Check(line, "TapShowBoosterPerPlayerReforges"))bTapShowBoosterPerPlayerReforges = atoi(line.c_str());
			
			if (INI_Value_Check(line, "AllowOpening"))bAllowOpening = atoi(line.c_str());
			if (INI_Value_Check(line, "NoDouble"))bNoDoubleBooster = atoi(line.c_str()); //V1
			if (INI_Value_Check(line, "NoDoubleBooster"))bNoDoubleBooster = atoi(line.c_str());

			if (INI_Value_Check(line, "AllowRefroging"))bAllowRefroging = atoi(line.c_str());
			if (INI_Value_Check(line, "NoDoubleReforging"))bNoDoubleReforging = atoi(line.c_str());
			
			if (INI_Value_Check(line, "NoAffinities"))bNoAffinities = atoi(line.c_str());
			if (INI_Value_Check(line, "NoPromos"))bBoosterContentRarityPromo = ! atoi(line.c_str()); //V2

			if (INI_Value_Check(line, "BoosterContentEditionTwilight"))bBoosterContentEditionTwilight = atoi(line.c_str());
			if (INI_Value_Check(line, "BoosterContentEditionRenegade"))bBoosterContentEditionRenegade = atoi(line.c_str());
			if (INI_Value_Check(line, "BoosterContentEditionLostSouls"))bBoosterContentEditionLostSouls = atoi(line.c_str());
			if (INI_Value_Check(line, "BoosterContentEditionAmii"))bBoosterContentEditionAmii = atoi(line.c_str());
			if (INI_Value_Check(line, "BoosterContentEditionRebirth"))bBoosterContentEditionRebirth = atoi(line.c_str());

			if (INI_Value_Check(line, "BoosterContentRarityUR"))bBoosterContentRarityUR = atoi(line.c_str());
			if (INI_Value_Check(line, "BoosterContentRarityR"))bBoosterContentRarityR = atoi(line.c_str());
			if (INI_Value_Check(line, "BoosterContentRarityUC"))bBoosterContentRarityUC = atoi(line.c_str());
			if (INI_Value_Check(line, "BoosterContentRarityC"))bBoosterContentRarityC = atoi(line.c_str());
			if (INI_Value_Check(line, "BoosterContentRarityPromo"))bBoosterContentRarityPromo = atoi(line.c_str());
			
			
			//Player
			if (INI_Value_Check(line, "P"))
			{
				vPlayer.push_back(new Tome_Player(entry(line, 0), entry(line, 1)));
				for (unsigned int i = 0; i < NumBoostersTypes;i++ )
					vPlayer[vPlayer.size() - 1]->iMaxBoosters[i] = atoi(entry(line, 2 + i).c_str());				
			}

			//Player Booster
			if (INI_Value_Check(line, "PB"))
			{
				iCountSemi = 0;
				for (char character : line) 
					if (character == ';') 
						iCountSemi++;

				vPlayer[vPlayer.size() - 1]->vBoosters.push_back(
					new Tome_Booster(entry(line, 0).c_str()));
				vPlayer[vPlayer.size() - 1]->vBoosters[vPlayer[vPlayer.size() - 1]->vBoosters.size() - 1]->iLfdnr = atoi(entry(line,1).c_str());

				
				for (unsigned int i = 2; i < iCountSemi; i++)
					if(atoi(entry(line, i).c_str()) != 0)
						vPlayer[vPlayer.size() - 1]->vBoosters[vPlayer[vPlayer.size() - 1]->vBoosters.size() - 1]->vCards.push_back(
							std::make_unique<SMJCard>(*Bro->J->GetSMJCard(atoi(entry(line,i).c_str()))));
			}
			//Player Booster Reforge
			if (INI_Value_Check(line, "PBR"))
			{
				iCountSemi = 0;
				for (char character : line)
					if (character == ';')
						iCountSemi++;

				for (auto B : vPlayer[vPlayer.size() - 1]->vBoosters)
					if (B->iLfdnr == atoi(entry(line, 0).c_str()))
						for (unsigned int i = 1; i < iCountSemi; i++)					
							B->vCards[i - 1]->reforged = atoi(entry(line, i).c_str());
						
			}
				
			ifFile.clear();
		}
		ifFile.close();

		// Update dependend data
		unsigned int iReforgeCount;
		for (auto P : vPlayer)
		{
			iReforgeCount = 0;
			for (auto B : P->vBoosters)
			{
				for (auto& C : B->vCards)
				{
					if (C->reforged == 2 && iReforgeCount < 4)
					{
						P->ReforgeBooster->vCards[iReforgeCount] = C;
						iReforgeCount++;
					}
					else if (C->reforged == 2 && iReforgeCount == 4) C->reforged = 1;
				}
			}
		}
		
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
	if( iVersion < CurrentTOMEVersion)
		switch (iVersion)
		{
		case 1:
			MISD("Convert to V2");
			for (auto P : vPlayer)
			{
				P->iMaxBoosters[14] = 0;
				for (auto B : P->vBoosters)
					for (auto C : B->vCards)
						C->reforged = 0;
			}
			iVersion = 2;
		case 2:
			bBoosterContentEditionTwilight = true;
			bBoosterContentEditionRenegade = true;
			bBoosterContentEditionLostSouls = true;
			bBoosterContentEditionAmii = true;
			bBoosterContentEditionRebirth = true;

			bBoosterContentRarityUR = true;
			bBoosterContentRarityR = true;
			bBoosterContentRarityUC = true;
			bBoosterContentRarityC = true;
			//bBoosterContentRarityPromo = true; //Conv during load

			iVersion = 3;
		case 3:

		default:
			bSaveGame();
		}
	
	MISE;
	return true;
}


void Tome_Game::Init()
{
	MISS;

	iVersion = 2;
	bHasGame = false;

	sGameID = "";
	sAdminID = "";

	bool bShowGlobalBoosterProgress = true;

	bTapShowPlayer = true;
	bTapShowPlayerBoosterOpen = false;
	bTapShowPlayerBoosterMax = false;

	bTapShowBooster = false;
	bTapShowBoosterUR = false;
	bTapShowBoosterR = false;
	bTapShowBoosterUC = false;
	bTapShowBoosterC = false;
	bTapShowBoosterBoosterType = false;
	iTapShowBoosterOrder = 0;
	bTapShowBoosterBoosters = false;
	bTapShowBoosterRefroges = false;

	bTapShowCards = false;
	bTapShowCardsUR = false;
	bTapShowCardsR = false;
	bTapShowCardsUC = false;
	bTapShowCardsC = false;
	iTapShowCardsOrder = 0;

	bTapShowBoosterPerPlayer = false;
	bTapShowBoosterPerPlayerUR = false;
	bTapShowBoosterPerPlayerR = false;
	bTapShowBoosterPerPlayerUC = false;
	bTapShowBoosterPerPlayerC = false;
	bTapShowBoosterPerPlayerBoosterType = false;
	iTapShowBoosterPerPlayerOrder = 0;
	bTapShowBoosterPerPlayerBoosters = false;
	bTapShowBoosterPerPlayerReforges = false;

	bAllowOpening = false;
	bNoDoubleBooster = false;

	bAllowRefroging = false;
	bNoDoubleReforging = false;
	
	bNoAffinities = false;

	bBoosterContentEditionTwilight = true;
	bBoosterContentEditionRenegade = true;
	bBoosterContentEditionLostSouls = true;
	bBoosterContentEditionAmii = true;
	bBoosterContentEditionRebirth = true;

	bBoosterContentRarityUR = true;
	bBoosterContentRarityR = true;
	bBoosterContentRarityUC = true;
	bBoosterContentRarityC = true;
	bBoosterContentRarityPromo = true;

	vPlayer.clear();
	MISE;
}



bool Tome_Game::bSaveGame()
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

		ofFile << "ShowGlobalBoosterProgress="<<bShowGlobalBoosterProgress << "\n";

		ofFile << "TapShowPlayer="<<bTapShowPlayer << "\n";
		ofFile << "TapShowPlayerBoosterOpen="<<bTapShowPlayerBoosterOpen << "\n";
		ofFile << "TapShowPlayerBoosterMax="<<bTapShowPlayerBoosterMax << "\n";

		ofFile << "TapShowBooster="<<bTapShowBooster << "\n";
		ofFile << "TapShowBoosterUR="<<bTapShowBoosterUR << "\n";
		ofFile << "TapShowBoosterR="<<bTapShowBoosterR << "\n";
		ofFile << "TapShowBoosterUC="<<bTapShowBoosterUC << "\n";
		ofFile << "TapShowBoosterC="<<bTapShowBoosterC << "\n";
		ofFile << "TapShowBoosterBoosterType=" << bTapShowBoosterBoosterType << "\n";		
		ofFile << "TapShowBoosterOrder="<<iTapShowBoosterOrder << "\n";
		ofFile << "TapShowBoosterBoosters=" << bTapShowBoosterBoosters << "\n";
		ofFile << "TapShowBoosterRefroges=" << bTapShowBoosterRefroges << "\n";

		ofFile << "TapShowCards="<<bTapShowCards << "\n";
		ofFile << "TapShowCardsUR="<<bTapShowCardsUR << "\n";
		ofFile << "TapShowCardsR="<<bTapShowCardsR << "\n";
		ofFile << "TapShowCardsUC="<<bTapShowCardsUC << "\n";
		ofFile << "TapShowCardsC="<<bTapShowCardsC << "\n";
		ofFile << "TapShowCardsOrder="<<iTapShowCardsOrder << "\n";

		ofFile << "TapShowBoosterPerPlayer="<<bTapShowBoosterPerPlayer << "\n";
		ofFile << "TapShowBoosterPerPlayerUR="<<bTapShowBoosterPerPlayerUR << "\n";
		ofFile << "TapShowBoosterPerPlayerR="<<bTapShowBoosterPerPlayerR << "\n";
		ofFile << "TapShowBoosterPerPlayerUC="<<bTapShowBoosterPerPlayerUC << "\n";
		ofFile << "TapShowBoosterPerPlayerC="<<bTapShowBoosterPerPlayerC << "\n";
		ofFile << "TapShowBoosterPerPlayerBoosterType="<<bTapShowBoosterPerPlayerBoosterType << "\n";
		ofFile << "TapShowBoosterPerPlayerOrder=" << iTapShowBoosterPerPlayerOrder << "\n";
		ofFile << "TapShowBoosterPerPlayerBoosters=" << bTapShowBoosterPerPlayerBoosters << "\n";
		ofFile << "TapShowBoosterPerPlayerReforges=" << bTapShowBoosterPerPlayerReforges << "\n";

		ofFile << "AllowOpening="<<bAllowOpening << "\n";
		ofFile << "NoDoubleBooster=" << bNoDoubleBooster << "\n";

		ofFile << "AllowRefroging="<<bAllowRefroging << "\n";
		ofFile << "NoDoubleReforging=" << bNoDoubleReforging << "\n";
		
		ofFile << "NoAffinities="<<bNoAffinities << "\n";

		ofFile << "BoosterContentEditionTwilight=" << bBoosterContentEditionTwilight << "\n";
		ofFile << "BoosterContentEditionRenegade=" << bBoosterContentEditionRenegade << "\n";
		ofFile << "BoosterContentEditionLostSouls=" << bBoosterContentEditionLostSouls << "\n";
		ofFile << "BoosterContentEditionAmii=" << bBoosterContentEditionAmii << "\n";
		ofFile << "BoosterContentEditionRebirth=" << bBoosterContentEditionRebirth << "\n";		

		ofFile << "BoosterContentRarityUR=" << bBoosterContentRarityUR << "\n";
		ofFile << "BoosterContentRarityR=" << bBoosterContentRarityR << "\n";
		ofFile << "BoosterContentRarityUC=" << bBoosterContentRarityUC << "\n";
		ofFile << "BoosterContentRarityC=" << bBoosterContentRarityC << "\n";
		ofFile << "BoosterContentRarityPromo=" << bBoosterContentRarityPromo << "\n";
		
		for (unsigned int i = 0; i < vPlayer.size(); i++)
		{
			ofFile << "P=" << vPlayer[i]->sPlayerID
				<< ";" << vPlayer[i]->sPlayerName << ";";
			for (unsigned int j = 0; j < NumBoostersTypes; j++)
				ofFile << vPlayer[i]->iMaxBoosters[j] << ";";
			ofFile << "\n";

			for (unsigned j = 0; j < vPlayer[i]->vBoosters.size(); j++)
			{
				//MISD(std::to_string(vPlayer[i]->vBoosters[j]->iLfdnr));
				ofFile << "PB=" << vPlayer[i]->vBoosters[j]->sType << ";"
					<< vPlayer[i]->vBoosters[j]->iLfdnr << ";";
				for (unsigned k = 0; k < vPlayer[i]->vBoosters[j]->vCards.size(); k++)
					if(vPlayer[i]->vBoosters[j]->vCards[k]->cardId != 0)
						ofFile << vPlayer[i]->vBoosters[j]->vCards[k]->cardId << ";";
				ofFile << "\n";
			}	

			for (unsigned j = 0; j < vPlayer[i]->vBoosters.size(); j++)
			{
				//MISD(std::to_string(vPlayer[i]->vBoosters[j]->iLfdnr));
				ofFile << "PBR=" << vPlayer[i]->vBoosters[j]->iLfdnr << ";";
				for (unsigned k = 0; k < vPlayer[i]->vBoosters[j]->vCards.size(); k++)
					if (vPlayer[i]->vBoosters[j]->vCards[k]->cardId != 0)
						ofFile << vPlayer[i]->vBoosters[j]->vCards[k]->reforged << ";";
				ofFile << "\n";
			}
		}

		ofFile.close();
	}
	
	MISE;
	return true;
}

bool Tome_Game::bCheckPlayer(std::string sPlayer)
{
	MISS;
	for (unsigned int i = 0; i < vPlayer.size(); i++)
		if (sPlayer == vPlayer[i]->sPlayerID)
		{
			MISEA("true");
			return true;
		}
	MISEA("false");
	return false;
}

void Tome_Game::AddPlayer()
{
	MISS;

	std::string sPlayerID;
	bool bFound;

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> distr(100000, 999999 - 1);

	do
	{
		bFound = false;
		sPlayerID = std::to_string(distr(gen));
		for (unsigned int i = 0; i < vPlayer.size(); i++)		
			if (sPlayerID == vPlayer[i]->sPlayerID)bFound = true;		
	} while (bFound);

	vPlayer.push_back(new Tome_Player(sPlayerID, "New Player"));

	MISE;
}

unsigned int Tome_Game::AllBoosters()
{
	MISS;
	unsigned int iReturn = 0;
	for (unsigned int i = 0; i < vPlayer.size(); i++)
	{
		//MISD(std::to_string(vPlayer[i]->vBoosters.size()))
		iReturn += vPlayer[i]->iOpendBoostersSum();
	}
	MISE;
	return iReturn;
}

unsigned int Tome_Game::AllBoostersMax()
{
	MISS;
	unsigned int iReturn = 0;
	for (unsigned int i = 0; i < vPlayer.size(); i++)
	{
		//MISD(std::to_string(vPlayer[i]->vBoosters.size()))
		iReturn += vPlayer[i]->iMaxBoostersSum();
	}
	MISE;
	return iReturn;
}

int Tome_Game::iGetPlayerIndex(std::string sPlayerID)
{
	for (unsigned int PlayerIndex = 0; PlayerIndex < vPlayer.size(); PlayerIndex++)
		if (vPlayer[PlayerIndex]->sPlayerID == sPlayerID)return PlayerIndex;
	return -1;
}