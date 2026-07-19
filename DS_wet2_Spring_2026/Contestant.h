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
    Contestant* parent;
    bool isActiv;
    Team* team{};
    Contestant* nextContestantEver{};

    Contestant(int id, int initialMissionAmount, int missedMissionAmount, int motivation, const Skill &skill,
    const Skill &skillMultiPrev, Contestant* parent, bool isActiv) :
        id(id), initialMissionAmount(initialMissionAmount), missedMissionAmount(missedMissionAmount),
        motivation(motivation), skill(skill), skillMultiPrev(skillMultiPrev), parent(parent), isActiv(isActiv){}
    Contestant(int id): id(id), initialMissionAmount(0), missedMissionAmount(0), motivation(0), skill(Skill()),
        skillMultiPrev(Skill()), parent(nullptr), isActiv(false){}
};

#endif //HW2_CONTESTANT_H
