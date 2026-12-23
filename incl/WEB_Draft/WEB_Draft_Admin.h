#ifndef WEB_Draft_Admin_H
#define WEB_Draft_Admin_H

#include "..\WEB\WEB_Utility.h"

#include <Wt/WFileUpload.h>

class WEB_Container_Draft;
//class WEB_Analyser;
struct Draft_Player_Struct;
struct Draft_BoosterSettings_Struct;

class WEB_Draft_Admin : public WebRefresh
{
public:

	WEB_Draft_Admin(WEB_Container_Draft*Con_);

	Wt::WTable *wtTabelleBoosterSettings;
	Wt::WTable* wtTabellePlayer;
	Wt::WTable* wtTabelleDraftBooster;

	Wt::WLineEdit* wlAmountCardsFromBoosterForPlayer;
	Wt::WLineEdit* wlAmountCardsFromBoosterBeforBurn;
	//Wt::WCheckBox* wcStartDraft;
	//Wt::WLineEdit* wlAmountBoostersForPlayers;

		
	Wt::WText *wtGameID;
	Wt::WText *wtAdminID;
	Wt::WAnchor *waLink;

	Wt::WPushButton *wbSave;
	Wt::WPushButton	*wbAddPlayer;
	Wt::WPushButton* wbGenerateBoosters;
	Wt::WPushButton* wbStartDraft;

	//Wt::WFileUpload  *wfuDropZone;
	//Wt::WTable *wtReplayResultCard;
	//Wt::WText		 *wtStatus;
	//WEB_Analyser* WA;
	
	static broker* Bro;
	static void learnBro(broker *_Bro) { Bro = _Bro; }

	void WRefresh();
private:
	WEB_Container_Draft *Con;
	void FixAndSavePlayer();
	void FixAndSaveBoosterSettings();
	void FixAndSaveDraftBooster();
	void CreateBoosters();	
	std::vector<Draft_Player_Struct*> Tabel_Player;
	std::vector<Draft_BoosterSettings_Struct*> Tabel_BoosterSettings;
};


#endif // WEB_Draft_Admin_H
