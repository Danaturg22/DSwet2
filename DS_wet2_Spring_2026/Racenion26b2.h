//
// 234218 Data Structures 1.
// Semester: 2026 B (Spring).
// Wet Exercise #2 - Racenion.
//
// The following header file contains all methods we expect you to implement.
// You MAY add private methods and fields of your own.
// DO NOT erase or modify the signatures of the public methods.
// DO NOT modify the preprocessors in this file.
// DO NOT use the preprocessors in your other code files.
//

#ifndef RACENION26B2_H_
#define RACENION26B2_H_
#include "Contestant.h"
#include "wet2util.h"
#include "Team.h"
#include "Tree.h"

struct TeamsById {						//so we can compare teams by id
	Team* team;
	TeamsById(Team* team) {
		this->team = team;
	}
	bool operator==(const TeamsById &other) const {return team->id == other.team->id;}
	bool operator>(const TeamsById &other) const {return team->id > other.team->id;}
	bool operator<(const TeamsById &other) const {return team->id < other.team->id;}
};

struct TeamByMotiv {
	//so we can compare teams by motivation
	Team* team;
	TeamByMotiv(Team* team) {
		this->team = team;
	}
	bool operator==(const TeamByMotiv &other) const {
		return team->motivations == other.team->motivations && team->id == other.team->id;
	}
	bool operator>(const TeamByMotiv &other) const {
		if (team->motivations != other.team->motivations) {
			return team->motivations > other.team->motivations;
		}
		return team->id > other.team->id;
	}
	bool operator<(const TeamByMotiv &other) const {
		if (team->motivations != other.team->motivations) {
			return team->motivations < other.team->motivations;
		}
		return team->id < other.team->id;
	}
};
	struct ContestantById {
		Contestant* contestant;
		ContestantById(Contestant* contestant) {
			this->contestant = contestant;
		}
		ContestantById() : contestant(nullptr) {}
		int getKey() const { return contestant->id; }
		bool operator==(const ContestantById &other) const { return contestant->id == other.contestant->id;}
		bool operator>(const ContestantById &other) const { return contestant->id > other.contestant->id; }
		bool operator<(const ContestantById &other) const { return contestant->id < other.contestant->id; }
	};




class Racenion {
private:
//UnionFind<Contestant*>* contestants;
AVL_BST<TeamsById> treeById;
AVL_BST<TeamByMotiv> treeByMotiv;
HashTable<ContestantById> contestantByIdHashTable;
Team* missionsMath(Team* team, int& missionOffset);
Team* skillsMath(Team* team, Skill& SkillOffset);
Team* allTeamsHead{};
Contestant* allContestantsHead{};
public:
	// <DO-NOT-MODIFY> {

	Racenion();
	virtual ~Racenion();

	StatusType add_team(int teamId);

	StatusType remove_team(int teamId);

	StatusType add_contestant(int contestantId,
	                          int teamId,
	                          const Skill &skill,
	                          int motivation,
	                          int missionsHad);

	output_t<int> duel(int teamId1, int teamId2);

	output_t<int> get_contestant_missions_number(int contestantId);

	output_t<int> get_team_experience(int teamId);

	output_t<int> get_ith_collective_motivation_team(int i);

	output_t<Skill> get_partial_team_skill(int contestantId);

	StatusType recruit(int recruitingTeamId, int recruitedTeamId);

	// } </DO-NOT-MODIFY>
};

#endif // RACENION26B2_H_
