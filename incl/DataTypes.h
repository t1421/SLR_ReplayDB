#ifndef DataTypes_H
#define DataTypes_H

#if defined BrokerTome || defined BrokerWeb
#include <Wt/WCheckBox.h>
#include <algorithm>
#endif

#if defined BrokerLotto
#include <Wt/WImage.h>
#endif

enum SMJPicType { Small, Big, ImgOnly, Lotto };

struct Allied {
	unsigned char i;
	unsigned char j;
	unsigned char v;
};

struct Team {
	std::string Name;
	unsigned long GroupID;
	unsigned short Value;
};

struct Card {
	unsigned short DeckCardID;
	unsigned long  CardFull;
	unsigned short CardID;
	unsigned short Upgrade;
	unsigned char  Charges;
	unsigned long  count;
};

struct Player {
	Player() {};
	Player(unsigned long long _PlayerID, std::string _Name):PlayerID(_PlayerID), Name(_Name){};
	std::string Name;
	unsigned long long PlayerID;
	unsigned long ActionPlayer;
	unsigned char GroupID;
	unsigned char IDinGroup;
	unsigned char Type;
	//unsigned char Cards;
	unsigned short CardsTotal;
#if defined BrokerDraft
	std::vector<std::shared_ptr<SMJCard>> Deck;
	unsigned int iPicksDone = 0;
	unsigned int iToPicks = 0;
	unsigned int iWaitingPicks = 0;
#else
	std::vector <Card*> Deck;
#endif
#if defined BrokerTome || defined BrokerWeb || defined BrokerLotto
	Wt::WCheckBox *wcBox;
	unsigned int iActionCount;
#endif 
#if defined BrokerPVP
	unsigned int iSaveID;
	std::vector <unsigned short> ActionsPerSec;
	std::vector <unsigned short> LastPlayStack;
#endif 
#if defined BrokerKing
	Player(std::string _Name):
		Name(_Name), iWins(0), iLosses(0)
	{ };
	unsigned int iWins;
	unsigned int iLosses;

	bool operator< (const Player& other) const { return Name < other.Name; }
	bool operator==(const Player& other) const { return Name == other.Name;}
#endif 
};

struct SQLPlayer
{
	unsigned int iPvE_EXP = 0;
	unsigned int iPvP_EXP = 100000;
	unsigned int iStreamMatches = 0;
	unsigned int iStreamWon = 0;
	SQLPlayer() {};
	SQLPlayer(unsigned int _iPvE_EXP, unsigned int _iPvP_EXP, unsigned int _iStreamMatches, unsigned int _iStreamWon):
		iPvE_EXP(_iPvE_EXP), iPvP_EXP(_iPvP_EXP), iStreamMatches(_iStreamMatches), iStreamWon(_iStreamWon){};
};

struct Action {
	unsigned long Time;
	//unsigned long Size;

	unsigned long Type;
	unsigned long Card;
	unsigned long Upgrade;
	unsigned long CardFull;

	unsigned long ActionPlayer;
	unsigned long long PlayerID;
	unsigned char Charges;

	unsigned int Position;
	float X;
	float Y;

	std::string AdditionalInfo;
	//std::string sActionName;
	

	Action() :Time(0), Type(0), Card(0), Upgrade(0), CardFull(0), ActionPlayer(0), PlayerID(0), Charges(0), AdditionalInfo(), X(0),Y(0) //, sActionName()
	{}

	//unsigned long Unit;
	//unsigned short UnitCount;

	//unsigned short Cardx;
	//unsigned short Cardy;
	//unsigned short Cardz;

	//unsigned long X;
	//unsigned long Y;
	//unsigned long Zero;

	//unsigned char Unknow8;

};

struct ActionSum {
	std::string sActionName;
	unsigned long ActionID;
	unsigned int iCount;
#if defined BrokerTome || defined BrokerWeb || defined BrokerLotto
	Wt::WCheckBox *wcBox;
	unsigned int iActionCount;
#endif 
};


struct ActionWeb {
	unsigned long Time;

	std::string Info;
	std::string sActionName;
	std::string sPlayerName;

	//int iImage;

	ActionWeb() : Time(0), Info(), sActionName(), sPlayerName()	{}
};

struct SMJCard {
	unsigned short cardId;
	std::string SMJid;
	std::string cardName;
	std::string cardNameSimple;
	std::string cardSlug;
	std::string DeckCodeId;
	char color;
	unsigned char orbsTotal;
	unsigned char orbsNeutral;
	unsigned char orbsFire;
	unsigned char orbsShadow;
	unsigned char orbsNature;
	unsigned char orbsFrost;
	unsigned char orbsFireShadow;
	unsigned char orbsNatureFrost;
	unsigned char orbsFireNature;
	unsigned char orbsShadowFrost;
	unsigned char orbsShadowNature;
	unsigned char orbsFireFrost;
	unsigned char type;
	unsigned char maxCharges;
	unsigned int powerCost[4];
	char affinity;
	char rarity;
	char promo;
	std::vector <int> vBoosters;	
	unsigned char movementType;
	unsigned char edition;

	int reforged;
	long long PlayerID;

	SMJCard():reforged(0), PlayerID(-1){};
	SMJCard(unsigned short _cardId) :cardId(_cardId), reforged(0) {};
};


struct Tome_Booster
{
	std::string sType;
	//std::vector <SMJCard*> vCards;
	std::vector<std::shared_ptr<SMJCard>> vCards;
	Tome_Booster(std::string _sType) :sType(_sType) {};
	Tome_Booster(std::string _sType, unsigned int _iLfdnr, long long _FirstDraftPlayer, long long _NextDraftPullPlayer) :
		sType(_sType), iLfdnr(_iLfdnr), FirstDraftPlayer(_FirstDraftPlayer), NextDraftPullPlayer(_NextDraftPullPlayer){};
	unsigned int iLfdnr;
	long long FirstDraftPlayer;
	long long NextDraftPullPlayer;
	unsigned int toPick()
	{
		unsigned int iReturn = 0;
		for (auto C : vCards)if (C->PlayerID == -1)iReturn++;
		return iReturn;
	}
	/*
	~Tome_Booster() {
		for (auto card : vCards) {
			delete card;
		}
		vCards.clear();
	}*/
};

struct ROW {
	std::string ID;
	unsigned long ReplayID;
	unsigned long Stamps[RankRowStamps];
	ROW() {}
	ROW(std::string _ID, unsigned long _ReplayID, unsigned long _Stamps[RankRowStamps]) :
		ID(_ID), ReplayID(_ReplayID) {
		for (unsigned int i = 0; i < RankRowStamps; i++)Stamps[i] = _Stamps[i];
	}
	ROW(std::string _ID, unsigned long _ReplayID) :
		ID(_ID), ReplayID(_ReplayID) {
		for (unsigned int i = 0; i < RankRowStamps; i++)Stamps[i] = 0;
	};

};

struct EventData
{
	std::string Name;
	unsigned long int Start;
	unsigned long int End;
	unsigned long int Hide;
	unsigned int RankType;
	std::string Link;
	unsigned int ID;

	EventData() {};

	EventData(unsigned int _ID, std::string _Name, std::string _Link) :
		ID(_ID), Name(_Name), Link(_Link) {};
};

struct QuestPlayer {
	QuestPlayer() {};
	QuestPlayer(std::string _PlayerID, std::string _PlayerName) :PlayerID(_PlayerID), PlayerName(_PlayerName) {};
	std::string PlayerID;
	std::string PlayerName;
	std::vector<std::pair<std::string, unsigned long long>> Stamps;
	bool UpdateEvent(std::string Event, unsigned long long Time)
	{
		for(auto E : Stamps)
			if (E.first == Event)
			{
				if (E.second > Time) return false;
				E.second = Time;
				return true;
			}

		Stamps.push_back(std::make_pair(Event, Time));
		return true;
	};
};




#if defined BrokerKing
struct KingGame {
	std::string ReplayID;
	std::string PlayerName1;
	std::string PlayerName2;
	std::string PlayerWinner;
	KingGame() { ReplayID = "";  PlayerName1 = ""; PlayerName2 = ""; PlayerWinner = ""; };

	KingGame(std::string _ReplayID, std::string _PlayerName1, std::string _PlayerName2, std::string _PlayerWinner) :
		ReplayID(_ReplayID), PlayerName1(_PlayerName1), PlayerName2(_PlayerName2), PlayerWinner(_PlayerWinner) {};
};
#endif 


#endif //DataTypes