#ifndef Utility_H
#define Utility_H

#include <string>
#include <ctime>

void Sleep(int time);

std::string formatString(const std::string& text, int length);

bool Checker(std::string &check, std::string name);
bool INI_Value_Check(std::string &check, std::string name);

inline bool File_exists(const std::string& name);

inline std::string ReplaceString(std::string subject, const std::string& search, const std::string& replace);

std::string sTime(unsigned long ulTime);
std::string sTimeFull(unsigned long ulTime);

std::string entry(std::string Liste, int pos);
std::string entry(std::string Liste, int pos, std::string delimiter);

unsigned long long STRtoNUM(std::string sIN);

void Twitch_Message(std::string ID, std::string Line1, std::string Line2, std::string Line3, std::string Line4, std::string Line5);
void Twitch_Message(std::string ID, std::string Line1, std::string Line2, std::string Line3, std::string Line4);
void Twitch_Message(std::string ID, std::string Line1, std::string Line2, std::string Line3);
void Twitch_Message(std::string ID, std::string Line1, std::string Line2);
void Twitch_Message(std::string ID, std::string Line1);

std::string TimeToText(std::time_t timestamp);
std::string TimeToDate(std::time_t timestamp);

std::string ExtractMapName(std::string rawMapName);

#endif //Utility_H


