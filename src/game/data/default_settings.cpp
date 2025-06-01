#include "default_settings.h"
	
const GameSettings DEFAULT_SETTINGS(
	ScoreSettings(
        ScoringMethod::LAST_SURVIVOR_END,
        WinCriterion::BY_SCORE,
        10, 2
    ),
	false,
	vector<string>(),
	vector<int>(),
	vector<int>(),
	vector<string>(),
	set<Upgrade::Type>({
        Upgrade::Type::GATLING,
        Upgrade::Type::LASER,
        Upgrade::Type::BOMB,
        Upgrade::Type::RC_MISSILE,
        Upgrade::Type::HOMING_MISSILE,
        Upgrade::Type::MINES,
        Upgrade::Type::DEATH_RAY
    })
);
