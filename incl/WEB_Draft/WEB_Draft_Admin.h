#ifndef WEB_Draft_Admin_H
#define WEB_Draft_Admin_H

#include "..\WEB\WEB_Utility.h"

class WEB_Container_Draft;
struct Draft_Player_Struct;
struct Draft_BoosterSettings_Struct;

class WEB_Draft_Admin : public WebRefresh
{
public:

	WEB_Draft_Admin(WEB_Container_Draft*Con_);

	Wt::WTable *wtTabelleBoosterSettings;
	Wt::WTable* wtTabellePlayer;
	Wt::WTable* wtTabelleDraftBooster;

	Wt::WComboBox* wcAmountCardsFromBoosterForPlayer;
	Wt::WComboBox* wcAmountCardsFromBoosterBeforBurn;
	Wt::WCheckBox* wcStartDraft;
	Wt::WCheckBox* wcRestrictedMode;
		
	Wt::WText *wtGameID;
	Wt::WText *wtAdminID;
	Wt::WAnchor *waLink;

	Wt::WPushButton *wbSave;
	Wt::WPushButton	*wbAddPlayer;
	Wt::WPushButton* wbGenerateBoosters;

	static broker* Bro;
	static void learnBro(broker *_Bro) { Bro = _Bro; }

	void WRefresh();
private:
	WEB_Container_Draft *Con;

	std::vector<Draft_Player_Struct*> Tabel_Player;
	std::vector<Draft_BoosterSettings_Struct*> Tabel_BoosterSettings;

	void FixAndSavePlayer();
	void FixAndSaveBoosterSettings();
	void FixAndSaveDraftBooster();
	void CreateBoosters();	
	void UpdateCombo();
};


#endif // WEB_Draft_Admin_H
