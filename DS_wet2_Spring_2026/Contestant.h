//
// Created by danat on 7/13/2026.
//
#pragma once
#ifndef HW2_CONTESTANT_H
#define HW2_CONTESTANT_H
#include "Team.h"
#include "wet2util.h"


struct Contestant {
    int id;
    int initialMissionAmount;
    int missedMissionAmount;
    int motivation;
    Skill skill;
    Skill skillMultiPrev;         //multiplication with all previous
    bool isActiv;
    Team* team;

    Contestant(int id, int initialMissionAmount, int missedMissionAmount, int motivation, const Skill &skill,
    const Skill &skillMultiPrev, bool isActiv) :
        id(id), initialMissionAmount(initialMissionAmount), missedMissionAmount(missedMissionAmount),
        motivation(motivation), skill(skill), skillMultiPrev(skillMultiPrev), isActiv(isActiv){}
    Contestant(int id, Team* team, const Skill& skill, int motivation, int initialMissionAmount, int missedMissionAmount, const Skill& skillMultiPrev):
     id(id), team(team), skill(skill), motivation(motivation),
     initialMissionAmount(initialMissionAmount), missedMissionAmount(missedMissionAmount),
     skillMultiPrev(skillMultiPrev), isActiv(true) {}
    Contestant(int id): id(id), initialMissionAmount(0), missedMissionAmount(0), motivation(0),
                        skill(Skill()),
                        skillMultiPrev(Skill()), isActiv(false), team(nullptr) {
    }
    Contestant(): id(0), initialMissionAmount(0), missedMissionAmount(0), motivation(0),
                  isActiv(false),
                  team(nullptr) {
    }
    int getKey(){return id;}
};

#endif //HW2_CONTESTANT_H

