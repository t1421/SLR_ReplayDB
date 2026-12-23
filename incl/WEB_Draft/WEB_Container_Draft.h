#ifndef WEB_CONTAINER_TOME_H
#define WEB_CONTAINER_TOME_H

#include "..\WEB\WEB_Server.h"
#include "..\WEB\WEB_Toolbar.h"
#include "..\..\incl\DataTypes.h" 

#include <Wt/WText.h>
#include <Wt/WFileUpload.h>
#include <Wt/WApplication.h>

class WEB_Draft_Login;
class WEB_Draft_Public; 
class WEB_Draft_Player;
class WEB_Draft_Admin;
class WEB_Draft_Leave;


#define Booster_Size_X 51
#define Booster_Size_Y 60

#define Card_Size_X 93
#define Card_Size_Y 128

class WEB_Container_Draft : public Wt::WApplication, public WEB_Server::Client, public WEB_Toolbar

{
public:
	WEB_Draft_Login* DLog;
	WEB_Draft_Public* DPub;
	WEB_Draft_Player* DPla;
	WEB_Draft_Admin *DAdm;
	WEB_Draft_Leave *DLev;
		
	//int BroGameID;
	Draft_Game* DG;

	std::string sParamGameID;
	std::string sParamAdminID;
	std::string sParamPlayerID;
	std::string sParamDebug;

	void connect();
	void disconnect();
	void processChatEvent(const MISEvent& event);

	//void DrawBooster(Wt::WTable *wtTabelle, std::vector <Tome_Booster*> vAllBoosters, unsigned int iSrc);
	//void DrawCard(Wt::WTable* wtTabelle, std::vector<std::unique_ptr<SMJCard>>& vAllCards);
	//std::string BoosterToFilter(std::vector <Tome_Booster*> vAllBoosters, unsigned int iSrc);
	//std::string getPlayerID();
	

	//----------------------------------------------------------------

	void WRefresh();

	WEB_Container_Draft(const Wt::WEnvironment& env);
	~WEB_Container_Draft();

	//BROKER
	static broker* Bro;
	static void learnBro(broker *_Bro) { Bro = _Bro; }


private:

	Wt::WContainerWidget *GlobaelContainer;
	Wt::WAnchor *waLink;
	//std::string sGetParam(const Wt::WEnvironment& env, std::string sParam);
	

};

#endif // WEB_CONTAINER_TOME_H


