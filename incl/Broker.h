#ifndef BROKER_H
#define BROKER_H

//#define DF_Debug

	#ifdef DF_Debug 
		#define MISD(___Mes___) Bro->B_StatusNew(__FUNCTION__, ___Mes___);
		#define MISERROR(___Mes___)Bro->B_StatusE("E", __FUNCTION__, ___Mes___);
		#define MISS MISD("-->");
		#define MISE MISD("<--");
		#define MISEA(___Mes___) MISD("<-- " ___Mes___);
	#else
		#define MISD(___Mes___); 
		#define MISERROR(___Mes___)Bro->B_StatusE("E", __FUNCTION__, ___Mes___);
		#define MISS
		#define MISE
		#define MISEA(___Mes___);
	#endif


#include <string>
#include <mutex> 
#include <vector>
#include <iomanip>
#include <map>

#define RankRowStamps 20

#define EventsMax 24 + 1

class DEBUG;
class SQL_MIS_New;
class Replay;
class LOAD;
class Manager;
class WEB_Main;
class MIS_Rank;
class CardBaseSMJ;
class Tome_Game;
class Draft_Game;
class LottoWeek;
class Challonge;
class Quiz;
class Stream;
class ROW;
class Player;

struct Tome_Booster;
struct SMJCard;
struct ROW;
struct QuestPlayer;
struct KingGame;

struct SQLPlayer;

class broker
{
public:
	broker();
	~broker();

	DEBUG* B;
	SQL_MIS_New* N;
	LOAD* L;
	Manager* M;
	WEB_Main *W;
	CardBaseSMJ *J;
	MIS_Rank* A[EventsMax];
	Challonge* C;
	Quiz* Q;
	Stream* S;

	broker* Bro;

	bool bAktive;

	void B_StatusNew(std::string Fun, std::string Wert);
	void B_StatusNew(std::string Fun, int Wert);
	void B_StatusE(std::string Modul, std::string Funktion, std::string Wert);

#if defined BrokerQuiz || defined BrokerWeb 
	unsigned long int L_getEEE_Now();
	unsigned long int L_StringToUNIXTime(const std::string& date);
	unsigned long int L_getEventRankMode(unsigned int iEvent);
	std::string L_getEventName(unsigned int iEvent);
	unsigned long int L_getEventStart(unsigned int iEvent);
	unsigned long int L_getEventEnd(unsigned int iEvent);
	unsigned long int L_getEventHide(unsigned int iEvent);
#endif	

#if defined BrokerWeb
	void INIT();
	unsigned int A_GetTotalPlayers(unsigned int iRANK);
	int A_AddPlayer(unsigned int iRANK, std::string _ID, unsigned long _ReplayID, unsigned long _Stamps[RankRowStamps]);
	int A_AddPlayer(unsigned int iRANK, std::string _ID, unsigned long _ReplayID, unsigned long _Stamps[RankRowStamps], unsigned long BestRunStamps[RankRowStamps]);
	int A_getRankMode(unsigned int iRANK);
	bool A_RemovePlayer(unsigned int iRANK, std::string _ID);
	bool A_UpdatePlayerField(unsigned int iRANK, std::string _ID, unsigned int _Field, unsigned long _Value);
	void A_UpdateRankMode(unsigned int iRANK);
	std::vector<ROW> A_getRankeROW(unsigned int iRANK);
	std::vector<ROW> A_getRankeROW(unsigned int iRANK, std::string _ID);
	
	std::vector<std::string> FreeNames;
	std::string getName();
	void saveName();
	std::mutex mtx;

	std::string GetTeamName(std::string sTeamID);
	void saveTeams();
	std::vector<std::pair<std::string, std::string>> TeamNames;

	std::vector< QuestPlayer*> QPlayer;
	void broker::saveQPlayer();
#endif

#if defined BrokerPVP || defined BrokerWeb || defined BrokerNormal
	std::map<unsigned long long, SQLPlayer> PlayerEXP;	
	unsigned int switchRankPvE(unsigned int iRank);
	unsigned int switchRankPvP(unsigned int iRank);
#endif

#if defined BrokerTome || defined BrokerLotto || defined BrokerKing || defined BrokerDraft
	void postChatEventMIS(std::string Value1);
	void postChatEventMIS(std::string Value1, std::string Value2);
	void postChatEventMIS(std::string Value1, std::string Value2, std::string Value3);
	void postChatEventMIS(std::string Value1, std::string Value2, std::string Value3, std::string Value4);
#endif

#if defined BrokerTome
	std::vector <Tome_Game*> vTomeGames;
	int getTomeGame(std::string sGameID);	
#endif

#if defined BrokerDraft
	std::vector <Draft_Game*> vDraftGames;
	Draft_Game* getDraftGame(std::string sGameID);
#endif

#if defined BrokerLotto
	void INIT();
	LottoWeek* getPullWeek();
	std::vector <LottoWeek*> vWeek;
	std::vector<std::pair<float,unsigned int>> LottoStages;	
#endif

#ifdef MIS_Count 
	void L_ReplayPlus();
#endif

#ifdef BrokerKing
	std::vector <KingGame> vKingGames;
	std::vector <Player> vKingPlayers;
	std::mutex mtx;

	void INIT();
	void SaveKing();
	void KalkKingPlayers();
	bool DublicateKingReplay(std::string ReplayID);
#endif
protected:
	

private:
	
};

#endif //BROKER_H



