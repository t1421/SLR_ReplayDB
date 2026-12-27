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

	Draft_Game* DG;

	std::string sParamGameID;
	std::string sParamAdminID;
	std::string sParamPlayerID;
	std::string sParamDebug;

	void connect();
	void disconnect();
	void processChatEvent(const MISEvent& event);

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
};


class BoosterBar : public Wt::WContainerWidget {
public:
	BoosterBar() {
		resize(Wt::WLength(100, Wt::LengthUnit::Percentage), 14);
		setOverflow(Wt::Overflow::Hidden);
		decorationStyle().setBackgroundColor(Wt::WColor("#999999"));

		done = addPart("#4caf50", "Booster Done");
		ready = addPart("#ff9800", "Booster To Do");
		waiting = addPart("#999999", "Booster Total");
	}

	void setValues(int d, int r, int w) {
		const double sum = d + r + w;
		setPart(done, d, sum);
		setPart(ready, r, sum);
		setPart(waiting, w, sum);
	}

private:
	Wt::WContainerWidget* done, * ready, * waiting;

	Wt::WContainerWidget* addPart(const char* color, const char* tip) {
		auto p = addWidget(std::make_unique<Wt::WContainerWidget>());
		p->setFloatSide(Wt::Side::Left);
		p->decorationStyle().setBackgroundColor(Wt::WColor(color));
		p->setToolTip(tip);
		return p;
	}

	void setPart(Wt::WContainerWidget* p, int value, double sum) {
		const double percent = sum > 0 ? 100.0 * value / sum : 0;
		p->resize(Wt::WLength(percent, Wt::LengthUnit::Percentage), 14);
	}
};
#endif // WEB_CONTAINER_TOME_H


