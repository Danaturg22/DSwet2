//
// Created by User on 18/07/2026.
//

#include "forNow.h"

StatusType Team::addContestant(Contestant cont) {
    StatusType tmp = contestants.insert(cont);
    if(tmp != StatusType::SUCCESS) {
        return tmp;
    }
    cont.missionNmWhenJoind = currMission;
    cont.skillOfPrevCont *= skill;
    skill *= cont.skill;
    xp += cont.motivation;
    return tmp;
}

StatusType Team::joinTeams(Team *otherTeam) {
    xp += otherTeam->getXp();
    skill *= otherTeam->getSkill();
    sumOfMotivations += otherTeam->getSumOfMotivations();
    return contestants.joinTables(otherTeam->contestants);
}
