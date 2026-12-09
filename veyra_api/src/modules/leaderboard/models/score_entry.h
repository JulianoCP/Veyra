#pragma once

#include <string>

namespace Veyra::Leaderboard
{
    struct ScoreEntry
    {
        std::string Player;
        int Score = 0;
    };
}