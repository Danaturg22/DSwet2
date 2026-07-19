//
// Created by danat on 7/13/2026.
//
#pragma once
#ifndef HW2_CONTESTANT_H
#define HW2_CONTESTANT_H
#include "Team.h"
#include "wet2util.h"
#include "unionFind.h"


struct Contestant {
    int id;
    int initialMissionAmount;
    int missedMissionAmount;
    int motivation;
    Skill skill;
    Skill skillMultiPrev;         //multiplication with all previous
    Contestant* parent;
    bool isActiv;
    /* to add to union find! - remind Dror
    int teamMissedMissions;         //only root changes when merging
    int teamSkill;
    */
    UnionFind<Contestant>* meInTheTree{};     //node in the union find that matches the contestant            // only parent points to team
    Team* team{};
    Contestant* nextContestantEver{};

    Contestant(int id, int initialMissionAmount, int missedMissionAmount, int motivation, const Skill &skill,
    const Skill &skillMultiPrev, Contestant* parent, bool isActiv, UnionFind<Contestant>* meInTheTree) :
        id(id), initialMissionAmount(initialMissionAmount), missedMissionAmount(missedMissionAmount),
        motivation(motivation), skill(skill), skillMultiPrev(skillMultiPrev), parent(parent), isActiv(isActiv),
        meInTheTree(meInTheTree) {}
    Contestant(int id): id(id), initialMissionAmount(0), missedMissionAmount(0), motivation(0), skill(Skill()),
        skillMultiPrev(Skill()), parent(nullptr), isActiv(false), meInTheTree(nullptr) {}
};

#endif //HW2_CONTESTANT_H
