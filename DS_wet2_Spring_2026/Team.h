//
// Created by danat on 7/13/2026.
//

#ifndef HW2_TEAM_H
#define HW2_TEAM_H
#include "Contestant.h"
#include "wet2util.h"

struct Contestant;

struct Team {
    int id;
    int missions;
    int motivations;
    int teamExp;
    int membersAmount;
    Contestant* unionFindRoot;
    Team* recruitingTeam{};
    int missionsMath{};
    Skill skillMath{};
    Team* nextTeamEver{};


    Team(int id, int missions, int motivations, int teamXP, int membersAmount, Contestant* unionFindRoot) :
        id(id),  missions(missions), motivations(motivations), teamExp(teamXP), membersAmount(membersAmount) ,
        unionFindRoot(unionFindRoot){}
    Team(int id) : id(id), missions(0), motivations(0), teamExp(0), membersAmount(0), unionFindRoot(nullptr){}
};

#endif //HW2_TEAM_H
