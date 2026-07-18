//
// Created by User on 18/07/2026.
//

#ifndef FORNOW_H
#define FORNOW_H

/***
 *just gapfillers till Dana finishes her part
 */

#include "hashTable.h"
#include "unionFind.h"

template <typename T> class Tree{
public:
 Tree()=default;
 StatusType add(T val);
 T* find(int key);
};

struct Contestant {
 int contestantId;
 int teamId;
 Skill skill;
 Skill skillOfPrevCont;
 int motivation;
 int missionsHad;
 int missionNmWhenJoind;
 bool isActive;

 Contestant(int contestantId,
                            int teamId,
                            const Skill &skill,
                            int motivation,
                            int missionsHad,
                            int missionNmWhenJoind): contestantId(contestantId), teamId(teamId),
                                              skill(skill), motivation(motivation),
                                              missionsHad(missionsHad), missionNmWhenJoind(missionNmWhenJoind),
                                              isActive(true) {
 }

 Contestant(int contestant_id): contestantId(contestantId), teamId(0), skill(), motivation(0),
                                missionsHad(0), missionNmWhenJoind(0),
                                isActive(true) {
 }

 int getKey(){return contestantId;}
};


class Team {
 int teamId;
 Skill skill;
 int xp;
 int currMission;
 int sumOfMotivations;
 HashTable<Contestant> contestants;
public:
 Team(int teamId): teamId(teamId), xp(0), currMission(0), sumOfMotivations(0) {
 }
 Team(int teamId, Skill skill, int xp, int currMission):
 teamId(teamId), skill(skill),xp(xp), currMission(currMission), sumOfMotivations(0){contestants.init(0);}
 ~Team() = default;
 int getKey() const {return teamId;}
 StatusType addContestant(Contestant cont);
 StatusType joinTeams(Team* otherTeam);
 int getXp() const {return xp;}
 Skill getSkill(){return skill;}
 int getCurrMission() const {return currMission;}
 int getSumOfMotivations() const {return sumOfMotivations;}
};
#endif //FORNOW_H
