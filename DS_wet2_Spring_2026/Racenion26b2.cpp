// You can edit anything you want in this file.
// However, you need to implement all public Racenion functions, which are provided below as a template.

#include "Racenion26b2.h"

#include <memory>

#include "Tree.h"
#include "unionFind.h"
#include "hashTable.h"

Racenion::Racenion() {
	contestantByIdHashTable.init(16);
}

Racenion::~Racenion() {}

StatusType Racenion::add_team(int teamId) {
	if (teamId <= 0) {
		return StatusType::INVALID_INPUT;
	}

	Team toCheck(teamId);		//local ver to check existing without memory leaks
	TeamsById temp(&toCheck);
	if (treeById.isExist(temp)) {
		return StatusType::FAILURE;
	}
	std::unique_ptr<Team> team;
	try {
		team.reset(new Team(teamId));
		TeamsById teamById(team.get());
		treeById.insert(teamById);
		TeamByMotiv teamByMotiv(team.get());
		treeByMotiv.insert(teamByMotiv);
	}
	catch (const std::bad_alloc&) {
		if (team) {		//if team exists
			TeamsById teamById(team.get());
			if (treeById.isExist(teamById)) {
				treeById.remove(teamById);
			}
			TeamByMotiv teamByMotiv(team.get());
			if (treeByMotiv.isExist(teamByMotiv)) {
				treeByMotiv.remove(teamByMotiv);
			}
		}
		return StatusType::ALLOCATION_ERROR;
	}
	team.release();
	return StatusType::SUCCESS;
}

StatusType Racenion::remove_team(int teamId) {
	if (teamId <= 0) {
		return StatusType::INVALID_INPUT;
	}
	Team toCheck = Team(teamId);
	TeamsById temp(&toCheck);
	TeamsById* inTheTree = treeById.find(temp);
	if (!inTheTree) {
		return StatusType::FAILURE;
	}
	toCheck.motivations = inTheTree->team->motivations;
	TeamByMotiv tempMotiv(&toCheck);
	treeById.remove(temp);
	treeByMotiv.remove(tempMotiv);
	//there is no deleting memory in this func
	return StatusType::SUCCESS;
}

StatusType Racenion::add_contestant(int contestantId,
									int teamId,
									const Skill &skill,
									int motivation,
									int missionsHad)
{
	if (!skill.isValid() || teamId <= 0 || contestantId <= 0 || motivation<0 || missionsHad < 0 ) {
		return StatusType::INVALID_INPUT;
	}
	Team tempTeam(teamId);
	TeamsById temp(&tempTeam);
	TeamsById* team = treeById.find(temp);
	if (team == nullptr) {
		return StatusType::FAILURE;
	}
	Contestant toCheck(contestantId);
	ContestantById contestantsById(&toCheck);
	if (contestantByIdHashTable.find(contestantsById) != nullptr){
		return StatusType::FAILURE;
	}
	Skill newSkillMultiPrev = (team->team->unionFindRoot == nullptr)? skill: team->team->unionFindRoot->skillMultiPrev * skill;
	std::unique_ptr<Contestant> cont;
	try {
		cont.reset(new Contestant(contestantId, missionsHad, team->team->missions, motivation,
		skill, newSkillMultiPrev, nullptr, true, nullptr));
	}
	catch (const std::bad_alloc&) {
		return StatusType::ALLOCATION_ERROR;
	}
	cont->team = team->team;
	ContestantById toInsert((cont.get()));
	StatusType insertContestant = contestantByIdHashTable.insert(toInsert);
	if (insertContestant != StatusType::SUCCESS) {
		contestantByIdHashTable.remove(toInsert);
		return StatusType::ALLOCATION_ERROR;
	}
	TeamByMotiv temp2(team->team);
	TeamByMotiv* teamM = treeByMotiv.find(temp2);
	treeByMotiv.remove(*teamM);
	team->team->motivations += motivation;
	TeamByMotiv updatedMotiv(team->team);
	treeByMotiv.insert(updatedMotiv);
	team->team->membersAmount++;
	team->team->unionFindRoot = cont.release();
	return StatusType::SUCCESS;
}


output_t<int> Racenion::duel(int teamId1, int teamId2) {
	if (teamId1 <= 0 || teamId2 <= 0 || teamId2 == teamId1) {
		return StatusType::INVALID_INPUT;
	}
	Team team1(teamId1);
	Team team2(teamId2);
	TeamsById toFind1(&team1);
	TeamsById toFind2(&team2);
	TeamsById* teamInTheTree1 = treeById.find(toFind1);
	TeamsById* teamInTheTree2 = treeById.find(toFind2);
	if(teamInTheTree1 == nullptr || teamInTheTree2 == nullptr) {
		return StatusType::FAILURE;
	}
	if (teamInTheTree1->team->membersAmount == 0 || teamInTheTree2->team->membersAmount == 0) {
		return StatusType::FAILURE;
	}
	int effective1 = teamInTheTree1->team->teamExp + teamInTheTree1->team->motivations;
	int effective2 = teamInTheTree2->team->teamExp + teamInTheTree2->team->motivations;
	teamInTheTree1->team->missions ++;
	teamInTheTree2->team->missions ++;
	Skill& skill1 = teamInTheTree1->team->unionFindRoot->skillMultiPrev;
	Skill& skill2 = teamInTheTree2->team->unionFindRoot->skillMultiPrev;
	if (effective1>effective2) {
		teamInTheTree1->team->teamExp +=3;
		return 1;
	}
	if (effective1<effective2) {
		teamInTheTree2->team->teamExp +=3;
		return 3;
	}
	else {
		if (skill1 > skill2) {		//team1 wins due to skill
			teamInTheTree1->team->teamExp +=3;
			return 2;
		}
		if (skill1 < skill2) {		//team2 wins due to skill
			teamInTheTree2->team->teamExp +=3;
			return 4;
		}
		teamInTheTree1->team->teamExp ++;
		teamInTheTree2->team->teamExp ++;
		return 0;
	}
}

output_t<int> Racenion::get_contestant_missions_number(int contestantId) {
	if(contestantId <= 0) {
		return StatusType::INVALID_INPUT;
	}
	Contestant toCheck(contestantId);
	ContestantById temp(&toCheck);
	ContestantById* cont = contestantByIdHashTable.find(temp);
	if(cont == nullptr) {
		return StatusType::FAILURE;
	}
	Contestant* contestant = cont->contestant;
	return contestant->initialMissionAmount + (contestant->team->missions - contestant->missedMissionAmount);
}
/*
	else {
		if(contestant->isActive == false) {
			return StatusType::SUCCESS;
			return contestant->missionsHad;
		}
		Team tmpT = Team(contestant->teamId);
		Team* team = teams.find(&tmpT);
		if(team != nullptr) {
			return StatusType::SUCCESS;
			return contestant->initialMissionAmount + (team->missions-contestant->missedMissionAmount);
		}
	}
	return 0;
}
*/

output_t<int> Racenion::get_team_experience(int teamId) {
	if (teamId<=0) {
		return StatusType::INVALID_INPUT;
	}
	Team toCheck(teamId);
	TeamsById temp(&toCheck);			//we created teamById with the given id
	TeamsById* teamInTheTree = treeById.find(temp);
	if(teamInTheTree == nullptr) {
		return StatusType::FAILURE;
	}
	return teamInTheTree->team->teamExp;
}


output_t<int> Racenion::get_ith_collective_motivation_team(int i) {
	auto* node = treeByMotiv.keyByRank(i);
	if(node == nullptr) {
		return StatusType::FAILURE;
	}
	return node->key.team->id;
}

output_t<Skill> Racenion::get_partial_team_skill(int contestantId) {
	if(contestantId <= 0) {
		return StatusType::INVALID_INPUT;
	}
	Contestant tmpC = Contestant(contestantId);
	ContestantById temp(&tmpC);
	ContestantById* cont = contestantByIdHashTable.find(temp);
	if(cont == nullptr) {
		return StatusType::FAILURE;
	}
	Contestant* contestant = cont->contestant;
	TeamsById toCheck(contestant->team);
	if (!treeById.isExist(toCheck)) {
		return StatusType::FAILURE;
	}
	return cont->contestant->skillMultiPrev;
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