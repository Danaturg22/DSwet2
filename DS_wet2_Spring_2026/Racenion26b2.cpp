// You can edit anything you want in this file.
// However, you need to implement all public Racenion functions, which are provided below as a template.

#include "Racenion26b2.h"

#include <memory>

#include "Tree.h"
#include "unionFind.h"
#include "hashTable.h"

Racenion::Racenion() {
	contestantByIdHashTable.init(23);// normal amount of participantes in amazing race, rounded to close prime number
}


Racenion::~Racenion() {
	Team* t = allTeamsHead;
	while (t != nullptr) {
		Team* next = t->nextTeamEver;
		delete t;
		t = next;
	}
	Contestant* c = allContestantsHead;
	while (c != nullptr) {
		Contestant* next = c->nextContestantEver;
		delete c;
		c = next;
	}
}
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
Team* raw = team.release();
  raw->nextTeamEver = allTeamsHead;
  allTeamsHead = raw;	return StatusType::SUCCESS;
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
	Skill newSkillMultiPrev;
	if (team->team->unionFindRoot == nullptr) {
		newSkillMultiPrev = skill;
	} else {
		Skill offset;
		skillsMath(team->team->unionFindRoot->team, offset);
		newSkillMultiPrev = (offset * team->team->unionFindRoot->skillMultiPrev)* skill;
	}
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
	cont->parent = team->team->unionFindRoot;
	Contestant* raw = cont.release();
	team->team->unionFindRoot = raw;
	raw->nextContestantEver = allContestantsHead;
	allContestantsHead = raw;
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
	Skill offset1, offset2;
	skillsMath(teamInTheTree1->team->unionFindRoot->team, offset1);
	Skill skill1 = offset1 *
	teamInTheTree1->team->unionFindRoot->skillMultiPrev;
	skillsMath(teamInTheTree2->team->unionFindRoot->team, offset2);
	Skill skill2 = offset2 *
	teamInTheTree2->team->unionFindRoot->skillMultiPrev;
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
	if (contestantId <= 0) {
		return StatusType::INVALID_INPUT;
	}
	Contestant toCheck(contestantId);
	ContestantById temp(&toCheck);
	ContestantById* found = contestantByIdHashTable.find(temp);
	if (found == nullptr) {
		return StatusType::FAILURE;
	}
	Contestant* contestant = found->contestant;
	int offset;
	Team* root = missionsMath(contestant->team, offset);
	int debug = contestant->initialMissionAmount + (root->missions + offset -
contestant->missedMissionAmount);
	return debug;
}
/*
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
}*/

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
	if (contestantId <= 0) {
		return StatusType::INVALID_INPUT;
	}
	Contestant toCheck(contestantId);
	ContestantById temp(&toCheck);
	ContestantById* found = contestantByIdHashTable.find(temp);
	if (found == nullptr) {
		return StatusType::FAILURE;
	}
	Contestant* contestant = found->contestant;
	Skill offset;
	Team* root = skillsMath(contestant->team, offset);
	TeamsById rootCheck(root);
	TeamsById* foundRoot = treeById.find(rootCheck);
	if (foundRoot == nullptr || foundRoot->team != root) {
		return StatusType::FAILURE;
	}
	return offset * contestant->skillMultiPrev;
}

/*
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
*/

 StatusType Racenion::recruit(int recruitingTeamId, int recruitedTeamId) {
      if (recruitingTeamId <= 0 || recruitedTeamId <= 0 || recruitingTeamId ==
  recruitedTeamId) {
          return StatusType::INVALID_INPUT;
      }
      Team team1(recruitingTeamId);
      Team team2(recruitedTeamId);
      TeamsById toFind1(&team1);
      TeamsById toFind2(&team2);
      TeamsById* teamInTheTree1 = treeById.find(toFind1);
      TeamsById* teamInTheTree2 = treeById.find(toFind2);
      if (teamInTheTree1 == nullptr || teamInTheTree2 == nullptr) {
          return StatusType::FAILURE;
      }
      if (teamInTheTree1->team->membersAmount == 0) {
          return StatusType::FAILURE;
      }

      Skill offsetA;
      skillsMath(teamInTheTree1->team->unionFindRoot->team, offsetA);
      Skill fullSkillA = offsetA *
  teamInTheTree1->team->unionFindRoot->skillMultiPrev;

      int sumRecruiting = teamInTheTree1->team->teamExp +
  teamInTheTree1->team->motivations
          + fullSkillA.getEffectiveSkill();

      if (teamInTheTree2->team->membersAmount != 0) {
          Skill offsetB;
          skillsMath(teamInTheTree2->team->unionFindRoot->team, offsetB);
          Skill fullSkillB = offsetB *
  teamInTheTree2->team->unionFindRoot->skillMultiPrev;
          int sumRecruited = teamInTheTree2->team->teamExp +
  teamInTheTree2->team->motivations
              + fullSkillB.getEffectiveSkill();
          if (sumRecruiting <= sumRecruited) {
              return StatusType::FAILURE;
          }
      }

	teamInTheTree2->team->missionsMath = teamInTheTree2->team->missions - teamInTheTree1->team->missions;
      teamInTheTree2->team->skillMath = fullSkillA;
      teamInTheTree2->team->recruitingTeam = teamInTheTree1->team;

      if (teamInTheTree2->team->unionFindRoot != nullptr) {
          teamInTheTree1->team->unionFindRoot =
  teamInTheTree2->team->unionFindRoot;
      }

      teamInTheTree1->team->teamExp += teamInTheTree2->team->teamExp;
      teamInTheTree1->team->membersAmount +=
  teamInTheTree2->team->membersAmount;

      TeamByMotiv oldA(teamInTheTree1->team);
      treeByMotiv.remove(oldA);
      TeamByMotiv oldB(teamInTheTree2->team);
      treeByMotiv.remove(oldB);
      teamInTheTree1->team->motivations += teamInTheTree2->team->motivations;
      TeamByMotiv newA(teamInTheTree1->team);
      treeByMotiv.insert(newA);

      treeById.remove(toFind2);

      return StatusType::SUCCESS;
  }
/*
Team* Racenion::missionsMath(Team* team, int& missionOffsetOut) {//for some reason it doesnt work with the reccursion, try with loops
	if (team->recruitingTeam == nullptr) {
		missionOffsetOut = 0;
		return team;
	}
	int parentOffset;
	Team* root = missionsMath(team->recruitingTeam, parentOffset);
	int totalOffset = team->missionsMath + parentOffset;
	team->recruitingTeam = root;
	team->missionsMath = totalOffset;
	missionOffsetOut = totalOffset;
	return root;
}*/
Team* Racenion::missionsMath(Team* team, int& missionOffset) {
	Team* root = team;
	Team* next = nullptr;
	Skill totalSkillOffset = Skill::identity();
	int currMath = 0;
	int totalMathOffset = 0;
	while (root->recruitingTeam != nullptr) {
		totalMathOffset += root->missionsMath;
		totalSkillOffset = root->skillMath * totalSkillOffset;
		root = root->recruitingTeam;
	}
	Team* curr = team;
	Skill ogSkill = Skill::identity();
	int calc = 0;
	Skill currOrig;
	while (curr != root) {
		next = curr->recruitingTeam;
		currOrig = curr->skillMath;
		curr->skillMath = totalSkillOffset * ogSkill.inv();
		ogSkill = currOrig * ogSkill;
		currMath = curr->missionsMath;
		curr->missionsMath = totalMathOffset - calc;
		calc += currMath;
		curr->recruitingTeam = root;
		curr = next;
	}
	missionOffset = totalMathOffset;
	return root;
}
/*
Team* Racenion::skillsMath(Team* team, Skill& skillOffset) {//for some reason it doesnt work with the reccursion, try with loops
	if (team->recruitingTeam == nullptr) {
		skillOffset = Skill();
		return team;
	}
	Skill parentOffset;
	Team* root = skillsMath(team->recruitingTeam, parentOffset);
	Skill totalOffset = parentOffset * team->skillMath;
	team->recruitingTeam = root;
	team->skillMath = totalOffset;
	skillOffset = totalOffset;
	return root;
}
*/

Team* Racenion::skillsMath(Team* team, Skill& skillOffset) {
	Team* root = team;
	Team* next = nullptr;
	Skill totalSkillOffset = Skill::identity();
	int currMath = 0;
	int totalMathOffset = 0;
	while (root->recruitingTeam != nullptr) {
		totalMathOffset += root->missionsMath;
		totalSkillOffset = root->skillMath * totalSkillOffset;
		root = root->recruitingTeam;
	}
	Team* curr = team;
	Skill ogSkill = Skill::identity();
	int calc = 0;
	Skill currOrig;
	while (curr != root) {
		next = curr->recruitingTeam;
		currOrig = curr->skillMath;
		curr->skillMath = totalSkillOffset * ogSkill.inv();
		ogSkill = currOrig * ogSkill;
		currMath = curr->missionsMath;
		curr->missionsMath = totalMathOffset - calc;
		calc += currMath;
		curr->recruitingTeam = root;
		curr = next;
	}
	skillOffset = totalSkillOffset;
	return root;
}
