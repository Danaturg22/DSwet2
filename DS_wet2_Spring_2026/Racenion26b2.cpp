// You can edit anything you want in this file.
// However, you need to implement all public Racenion functions, which are provided below as a template.

#include "Racenion26b2.h"

Racenion::Racenion() {

}

Racenion::~Racenion() {}

StatusType Racenion::add_team(int teamId) {
	return StatusType::FAILURE;
}

StatusType Racenion::remove_team(int teamId) {
	return StatusType::FAILURE;
}

StatusType Racenion::add_contestant(int contestantId,
                                    int teamId,
                                    const Skill &skill,
                                    int motivation,
                                    int missionsHad)
{
	if(skill.isValid() && contestantId > 0 && teamId > 0 && motivation >=0 && missionsHad >=0) {
		Team** team = teamsTree.find(teamId);
		if(team != nullptr){
			Contestant cont(contestantId, teamId, skill, motivation, missionsHad,(*team)->getCurrMission());
			StatusType tmp = (*team)->addContestant(cont);
			if(tmp != StatusType::SUCCESS) {
				return tmp;
			}
			tmp = contestants.insert(cont);
			if(tmp != StatusType::SUCCESS) {
				return tmp;
			}
			return StatusType::SUCCESS;
		}
	}
	return StatusType::FAILURE;
}

output_t<int> Racenion::duel(int teamId1, int teamId2) {
	return 0;
}

output_t<int> Racenion::get_contestant_missions_number(int contestantId) {
	if(contestantId <= 0) {
		return StatusType::FAILURE;
	}
	Contestant tmpC = Contestant(contestantId);
	Contestant* contestant = contestants.find(tmpC);
	if(contestant == nullptr) {
		return StatusType::FAILURE;
	}
	else {
		if(contestant->isActive == false) {
			return StatusType::SUCCESS;
			return contestant->missionsHad;
		}
		Team tmpT = Team(contestant->teamId);
		Team* team = teams.find(&tmpT);
		if(team != nullptr) {
			return StatusType::SUCCESS;
			return contestant->missionsHad + (team->getCurrMission()-contestant->missionNmWhenJoind);
		}
	}
	return 0;
}

output_t<int> Racenion::get_team_experience(int teamId) {
	return 0;
}

output_t<int> Racenion::get_ith_collective_motivation_team(int i) {
	return 0;
}

output_t<Skill> Racenion::get_partial_team_skill(int contestantId) {
	if(contestantId <= 0) {
		return StatusType::FAILURE;
	}
	Contestant tmpC = Contestant(contestantId);
	Contestant* contestant = contestants.find(tmpC);
	if(contestant == nullptr) {
		return StatusType::FAILURE;
	}
	return contestant->skillOfPrevCont;
}

StatusType Racenion::recruit(int recruitingTeamId, int recruitedTeamId) {
	StatusType tmpStatus = StatusType::SUCCESS;
	Team tmpTeam = Team(recruitingTeamId);
	Team* recruitingTeam = teams.find(&tmpTeam);
	tmpTeam = Team(recruitedTeamId);
	Team* recruitedTeam = teams.find(&tmpTeam);
	if(recruitedTeam != recruitingTeam) {
		if((recruitingTeam->getSkill().getEffectiveSkill()+recruitingTeam->getSumOfMotivations()+recruitingTeam->getXp()) >
			(recruitedTeam->getSkill().getEffectiveSkill() + recruitedTeam->getSumOfMotivations()+recruitedTeam->getXp())) {
			tmpStatus = recruitingTeam->joinTeams(recruitedTeam);
			if(tmpStatus == StatusType::SUCCESS) {
				teams.orderdUnion(recruitingTeam, recruitedTeam);
			}
		}
	}
	return StatusType::FAILURE;
}
