#ifndef WEB_Draft_Public_H
#define WEB_Draft_Public_H

#include "../WEB/WEB_Toolbar.h"

class WEB_Container_Draft;
class BoosterBar;

class WEB_Draft_Public : public WebRefresh
{
public:

	WEB_Draft_Public(WEB_Container_Draft*Con_);

	Wt::WSlider* slider;

	Wt::WText *wtGameID;
	Wt::WAnchor *waLink;

	Wt::WText* wtRules;

	Wt::WTable* wtInfos;
	Wt::WTable* wtTabelle;

	BoosterBar* TotalBar;

	static broker* Bro;
	static void learnBro(broker *_Bro) { Bro = _Bro; }

	void WRefresh();

private:
	WEB_Container_Draft*Con;

};


#endif // WEB_Draft_Public_H
