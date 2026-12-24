#ifndef ROBOT_GAME_ROBOT_H_
#define ROBOT_GAME_ROBOT_H_

#include <vector>

#include "bounded_value.h"
#include "inventory.h"
#include "skills/iskill.h"
#include "status/istatus.h"
#include "team.h"

class Robot {
public:
	Robot(Team team, int max_health, int attack_points, int max_energy,
		int experience_for_next_rank, bool is_player = false);
	~Robot();
	Robot(const Robot&) = delete;
	Robot& operator=(const Robot&) = delete;
	Robot(Robot&&) = delete;
	Robot& operator=(Robot&&) = delete;

	Team GetTeam() const;
	bool IsHostileTo(const Robot& other) const;
	bool IsAlive() const;
	bool NeedsHealing() const;

	int Health() const;
	int MaxHealth() const;
	int AttackPower() const;
	int BaseAttackPower() const;
	int Energy() const;
	int MaxEnergy() const;
	int Experience() const;
	int ExperienceForNextRank() const;
	int Rank() const;
	int PendingUpgrades() const;
	int SkillCount() const;
	const ISkill& SkillAt(int index) const;

	bool CanInteractWith(const Robot& target) const;
	void Interact(Robot& target);
	void Attack(Robot& target, int bonus_damage = 0);

	int TakeDamage(int amount);
	int Heal(int amount);

	bool TrySpendEnergy(int amount);
	void RestoreEnergy(int amount);
	void GainExperience(int amount);
	void PromoteToRank(int target_rank);
	void RestoreState(int health, int energy, int experience, int rank, int pending_upgrades);

	void AddSkill(SkillKind kind, int upgrade_level = 0);
	bool UseSkill(SkillKind kind, GameField& field, ISkillParamProvider& provider);
	const ISkill* FindSkill(SkillKind kind) const;

	void SpendUpgradeOnSkill(SkillKind kind);
	void SpendUpgradeToLearn(SkillKind kind);
	void ClearPendingUpgrades();

	const char* AddStatus(StatusKind kind, int amount = 1, int bonus = 0);
	bool CanMove() const;
	void NotifyTurnEnd();
	void PrepareForNextLevel(bool keep_statuses);

	Inventory* GetInventory();
	const Inventory* GetInventory() const;
	int StatusCount() const;
	const IStatus& StatusAt(int index) const;

private:
	static constexpr int kInitialRank = 1;
	static constexpr int kKillExperienceBonus = 10;
	static constexpr int kHealthPerRank = 20;
	static constexpr int kAttackPerRank = 3;
	static constexpr int kEnergyPerRank = 5;
	static constexpr int kExperienceGrowthPercent = 150;
	static constexpr int kPercentBase = 100;
	static constexpr int kMinHealPower = 1;
	static constexpr int kHealAttackDivisor = 2;

	Team team_;
	BoundedValue health_;
	int attack_points_;
	bool processing_turn_end_ = false;
	BoundedValue energy_;
	BoundedValue experience_;
	int rank_;
	int pending_upgrades_ = 0;
	std::vector<ISkill*> skills_;
	std::vector<IStatus*> statuses_;
	Inventory* inventory_ = nullptr;

	void RankUp();
	void GrowRankStats(int rank_count);
	int FindSkillIndex(SkillKind kind) const;
	bool NotifySkillUse();
	int NextRankExperience(int current_maximum) const;
	int HealPower() const;
	void StoreStatus(IStatus* status);
	void RemoveExpiredStatuses();
};

#endif  // ROBOT_GAME_ROBOT_H_
