#ifndef WEB_Draft_Player_H
#define WEB_Draft_Player_H

#include "..\WEB\WEB_Utility.h"

class WEB_Container_Draft;
//class WEB_Analyser;

class WEB_Draft_Player : public WebRefresh
{
public:

	WEB_Draft_Player(WEB_Container_Draft*Con_);
	Wt::WTable *wtBooster;
	Wt::WTable *wtCards;
	//Wt::WTable *wtHistory;
	//Wt::WTable* wtReforge;
	Wt::WTable* wtFilter;
	Wt::WLineEdit *wlFilter;
	Wt::WLineEdit* wlDeckCode;
	Wt::WLineEdit* wlDeckCodeReturn;
	//Wt::WPushButton* wbReforge;

	Wt::WText *wtGameID;
	Wt::WText *wtPlayerID;

	Wt::WAnchor *waLink;

	//Wt::WFileUpload  *wfuDropZone;	
	//Wt::WText		 *wtStatus;
	//WEB_Analyser* WA;

	static broker* Bro;
	static void learnBro(broker *_Bro) { Bro = _Bro; }

	void WRefresh();
	//void UpdateReforgeBoosterTabelle();
	//void UpdateReforgeOverview();
private:
	WEB_Container_Draft*Con;
};


#endif // WEB_Draft_Player_H
