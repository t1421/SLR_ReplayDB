#ifndef WEB_Draft_Login_H
#define WEB_Draft_Login_H

#include "..\WEB\WEB_Utility.h"

class WEB_Container_Draft;

class WEB_Draft_Login : public WebRefresh
{
public:

	WEB_Draft_Login(WEB_Container_Draft*Con_);

	Wt::WText		*wtStatus;
	Wt::WText		*wtPublic;
	Wt::WText		*wtPlayer;
	Wt::WText		*wtAdmin;
	Wt::WLineEdit   *wlGameID;
	Wt::WLineEdit   *wlUserID;
	Wt::WPushButton	*wbJoin;
	Wt::WPushButton	*wbNewGame;
	//Wt::WRadioButton *wrType[3];
	std::shared_ptr<Wt::WButtonGroup> gbJoinMode;
		
	static broker* Bro;
	static void learnBro(broker *_Bro) { Bro = _Bro; }

	void Parameter(std::string sGameID, std::string sPlayerID, std::string sAdminID);

	void WRefresh();

private:
	WEB_Container_Draft*Con;
	void JoinPublic();
	void JoinPlayer();
	void JoinAdmin();
	
};

#endif // WEB_Draft_Login_H

