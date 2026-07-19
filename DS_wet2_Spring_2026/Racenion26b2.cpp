// You can edit anything you want in this file.
// However, you need to implement all public Racenion functions, which are provided below as a template.

#include "Racenion26b2.h"

#include <memory>

#include "Tree.h"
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
		team->teamTotalSkill = Skill::identity();
		team->skillMath = Skill::identity();
		TeamsById teamById(team.get());
		treeById.insert(teamById);
		TeamByMotiv teamByMotiv(team.get());
		treeByMotiv.insert(teamByMotiv);
	}
	catch (const std::bad_alloc&) {
		if (team) {
			//if team exists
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
	allTeamsHead = raw;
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
	inTheTree->team->isActive = false;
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
									int missionsHad) {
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
	if (contestantByIdHashTable.find(toCheck) != nullptr){
		return StatusType::FAILURE;
	}
	Skill newSkillMultiPrev = team->team->teamTotalSkill * skill;
	team->team->teamTotalSkill = newSkillMultiPrev;
	Contestant toInsert(contestantId, team->team, skill, motivation, missionsHad, team->team->missions, newSkillMultiPrev);
	if (contestantByIdHashTable.insert(toInsert) != StatusType::SUCCESS) {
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
	const Skill& skill1 = teamInTheTree1->team->teamTotalSkill;
	const Skill& skill2 = teamInTheTree2->team->teamTotalSkill;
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
	Contestant* found = contestantByIdHashTable.find(toCheck);
	if (found == nullptr) {
		return StatusType::FAILURE;
	}
	int offset;
	Team* root = missionsMath(found->team, offset);
	Team* live = root->liveTeam;
	return found->initialMissionAmount + (live->missions + offset - found->missedMissionAmount);
}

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
	Contestant* found = contestantByIdHashTable.find(toCheck);
	if (found == nullptr) {
		return StatusType::FAILURE;
	}
	Skill offset;
	Team* root = skillsMath(found->team, offset);
	if (!root->liveTeam->isActive) {
		return StatusType::FAILURE;
	}
	return offset * found->skillMultiPrev;
}

 StatusType Racenion::recruit(int recruitingTeamId, int recruitedTeamId) {
	if (recruitingTeamId <= 0 || recruitedTeamId <= 0 || recruitingTeamId == recruitedTeamId) {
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
	Skill fullSkillA = teamInTheTree1->team->teamTotalSkill;
	int sumRecruiting = teamInTheTree1->team->teamExp + teamInTheTree1->team->motivations + fullSkillA.getEffectiveSkill();
	if (teamInTheTree2->team->membersAmount != 0) {
		int sumRecruited = teamInTheTree2->team->teamExp + teamInTheTree2->team->motivations
			+ teamInTheTree2->team->teamTotalSkill.getEffectiveSkill();
		if (sumRecruiting <= sumRecruited) {
			return StatusType::FAILURE;
		}
	}

	// Union-by-size on the recruit offset-forest (over Team objects, independent of
	// which team's id survives), so findRoot (path compression alone) stays
	// O(log*k) amortized instead of O(log k). teamInTheTree1->team / teamInTheTree2->team
	// themselves are NEVER swapped -- they always remain the actual game identities.
	Skill dummySkill;
	Team* rA = skillsMath(teamInTheTree1->team, dummySkill);
	Team* rB = skillsMath(teamInTheTree2->team, dummySkill);

	int fixM = teamInTheTree2->team->missions - teamInTheTree1->team->missions;
	Skill fixS = fullSkillA;

	Team* newRoot;
	if (rA->countSubTeams >= rB->countSubTeams) {
		rB->missionsMath = rB->missionsMath + fixM - rA->missionsMath;
		rB->skillMath    = rA->skillMath.inv() * fixS * rB->skillMath;
		rB->recruitingTeam = rA;
		rA->countSubTeams += rB->countSubTeams;
		newRoot = rA;
	} else {
		rB->missionsMath = rB->missionsMath + fixM;
		rB->skillMath    = fixS * rB->skillMath;
		rA->missionsMath = rA->missionsMath - rB->missionsMath;
		rA->skillMath    = rB->skillMath.inv() * rA->skillMath;
		rA->recruitingTeam = rB;
		rB->countSubTeams += rA->countSubTeams;
		newRoot = rB;
	}
	newRoot->liveTeam = teamInTheTree1->team;

	teamInTheTree1->team->teamExp += teamInTheTree2->team->teamExp;
	teamInTheTree1->team->membersAmount += teamInTheTree2->team->membersAmount;
	teamInTheTree1->team->teamTotalSkill = teamInTheTree1->team->teamTotalSkill * teamInTheTree2->team->teamTotalSkill;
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

Team* Racenion::missionsMath(Team* team, int& missionOffset) {
	if (team == nullptr) {
		missionOffset = 0;
		return nullptr;
	}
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
	missionOffset = totalMathOffset + root->missionsMath;
	return root;
}

Team* Racenion::skillsMath(Team* team, Skill& skillOffset) {
	if (team == nullptr) {
		skillOffset = Skill::identity();
		return nullptr;
	}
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
	skillOffset = root->skillMath * totalSkillOffset;
	return root;
}
