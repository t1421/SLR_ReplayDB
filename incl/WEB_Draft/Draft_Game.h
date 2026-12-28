#ifndef Tome_Game_H
#define Tome_Game_H

#define NumBoostersTypes 14 + 1
#include "..\DataTypes.h"

bool compareCardColour(const std::shared_ptr<SMJCard>& a, const std::shared_ptr<SMJCard>& b);
bool compareBooster(const Tome_Booster* a, const Tome_Booster* b);

class Draft_Game
{
public:

	int iVersion;
	bool bHasGame;

	std::string sGameID;
	std::string sAdminID;

	unsigned int iAmountCardsFromBoosterForPlayer;
	unsigned int iAmountCardsFromBoosterBeforBurn;
	bool bStartDraft;
	bool bRestrictedMode;
	unsigned int iRestrictedCounter;

	std::vector <Player*> vPlayer;
	std::vector <Tome_Booster*> vBoosters;
	std::vector<std::pair<std::string, unsigned int>> BoostersSettings;

	Player* getPlayer(long long PlayerID);

	Draft_Game();
	Draft_Game(std::string _sGameID);

	void Init();
	void AddPlayer();
	bool bCheckPlayer(std::string sPlayer);

	bool bNewGame();	
	
	bool bLoadGame(std::string _sGameID);
	bool bSaveGame();
	int iGetPlayerIndex(unsigned long long iPlayerID);
	void FixCardsOfPlayer();
	int Pull(long long PlayerID, Tome_Booster* TB, std::shared_ptr < SMJCard> BC);
	int SetNextPlayerInBooster(Tome_Booster* TB);
	std::string RuleText();
	bool UpdateRestrictedCounter();

	static broker* Bro;
	static void learnBro(broker *_Bro) { Bro = _Bro; }

	~Draft_Game() {
		for (auto player : vPlayer)delete player;
		vPlayer.clear();

		for (auto booster : vBoosters)delete booster;
		vBoosters.clear();
	}

};


#endif // WEB_Tome_Debug_H
