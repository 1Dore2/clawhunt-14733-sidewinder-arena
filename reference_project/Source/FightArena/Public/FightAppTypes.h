#pragma once

#include <cstdint>

namespace FightApp
{
enum class Screen : std::uint8_t
{
    Title,
    CharacterSelect,
    Fight
};

enum class Button : std::uint8_t
{
    Jump = 0,
    Light,
    Heavy,
    Special,
    Throw,
    Confirm,
    Back,
    MenuLeft,
    MenuRight,
    OppLeft,
    OppRight,
    Difficulty1,
    Difficulty2,
    Difficulty3,
    Count
};
}
