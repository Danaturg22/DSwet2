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
    bool isActive;
    Team* recruitingTeam;
    int missionsMath{};
    Skill skillMath{};
    Team* nextTeamEver{};
    Skill teamTotalSkill{Skill::identity()};
    int countSubTeams = 1;//the team subteam of itself
    Team* liveTeam = this;//valid only when I am the offset-forest root: which currently-alive team I represent

    Team(int id, int missions, int motivations, int teamXP, int membersAmount, Contestant* unionFindRoot) :
        id(id),  missions(missions), motivations(motivations), teamExp(teamXP), membersAmount(membersAmount) , recruitingTeam(nullptr),
    isActive(true){teamTotalSkill = Skill::identity();skillMath = Skill::identity();}
    Team(int id) : id(id), missions(0), motivations(0), teamExp(0), membersAmount(0), recruitingTeam(nullptr), isActive(true){teamTotalSkill = Skill::identity();skillMath = Skill::identity();}
};

#endif //HW2_TEAM_H
